#!/usr/bin/env node
// Prévisualise un fragment HTML ou un fichier Markdown Reveal (cours/.../cours/*.{html,md})
// Usage: node scripts/preview.js cours/representation_nombres/cours/histoire_des_bases.md
const fs = require('node:fs');
const path = require('node:path');
const { spawn } = require('node:child_process');

const root = path.resolve(__dirname, '..');
const sourceArg = process.argv[2];
if (!sourceArg) {
  console.error('Usage: node scripts/preview.js <fichier.html|fichier.md> [--no-serve]');
  process.exit(1);
}

const sourcePath = path.resolve(root, sourceArg);
const ext = path.extname(sourcePath);
const baseName = path.basename(sourcePath, ext) + '.html';
const buildDir = path.join(root, 'build');
const outPath = path.join(buildDir, baseName);

const mdPathFromBuild = path.relative(buildDir, sourcePath).split(path.sep).join('/');

let slidesBody;
if (ext === '.md') {
  slidesBody = `                <section
                    data-markdown="${mdPathFromBuild}"
                    data-separator="^\\n---\\n$"
                    data-vertical-separator="^\\n--\\n$"
                    data-charset="utf-8">
                </section>
`;
} else if (ext === '.html') {
  slidesBody = fs.readFileSync(sourcePath, 'utf8');
} else {
  console.error('Format non supporté (utilisez .html ou .md)');
  process.exit(1);
}

const markdownPlugin = ext === '.md'
  ? `    import RevealMarkdown from "../reveal.js/plugin/markdown/markdown.esm.js";
`
  : '';

const markdownInit = ext === '.md' ? 'RevealMarkdown, ' : '';

const header = `<!DOCTYPE html>
<html lang="fr">
<head>
    <meta charset="utf-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Prévisualisation — ${baseName}</title>
    <link rel="stylesheet" href="../reveal.js/dist/reveal.css">
    <link rel="stylesheet" href="../reveal.js/dist/theme/dracula.css">
    <link rel="stylesheet" href="../css/highlight-dracula.css">
    <link rel="stylesheet" href="../reveal.js/plugin/math/katex.min.css">
    <link rel="stylesheet" href="../css/cours.css">
</head>
<body>
    <div class="reveal">
        <div class="slides">
`;

const footer = `        </div>
    </div>
<script type="module">
    import Reveal from "../reveal.js/dist/reveal.esm.js";
${markdownPlugin}    import RevealNotes from "../reveal.js/plugin/notes/notes.esm.js";
    import RevealMath from "../reveal.js/plugin/math/math.esm.js";
    import RevealHighlight from "../reveal.js/plugin/highlight/highlight.esm.js";

    Reveal.initialize({
        width: 1920,
        height: 1080,
        margin: 0.04,
        minScale: 0.2,
        maxScale: 2.0,
        plugins: [${markdownInit}RevealNotes, RevealMath.KaTeX, RevealHighlight],
        hash: true,
        highlight: { highlightOnLoad: true }
    });
</script>
</body>
</html>
`;

fs.mkdirSync(buildDir, { recursive: true });
fs.writeFileSync(outPath, header + slidesBody + footer, 'utf8');
console.log(`Build : build/${baseName}`);
if (ext === '.md') {
  console.log(`Source MD : ${sourceArg}`);
}

if (process.argv.includes('--no-serve')) {
  process.exit(0);
}

const port = process.env.PREVIEW_PORT || '1947';
const url = `http://127.0.0.1:${port}/build/${baseName}`;
const server = spawn('python3', ['-m', 'http.server', port, '--bind', '127.0.0.1'], {
  cwd: root,
  stdio: 'inherit',
  detached: false,
});

server.on('error', (err) => {
  console.error(err);
  process.exit(1);
});

console.log(`\n→ ${url}\n   Ctrl+C pour arrêter\n`);

const openCmd = process.platform === 'darwin' ? 'open' : 'xdg-open';
spawn(openCmd, [url], { stdio: 'ignore', detached: true }).unref();

process.on('SIGINT', () => {
  server.kill();
  process.exit(0);
});
