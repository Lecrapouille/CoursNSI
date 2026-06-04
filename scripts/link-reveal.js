#!/usr/bin/env node
/**
 * Lien symbolique reveal.js → node_modules/reveal.js
 * (chemins attendus par le kit de style et build_course.py)
 */
const { symlink, rm, access } = require('node:fs/promises');
const { constants } = require('node:fs');
const path = require('node:path');

const root = path.resolve(__dirname, '..');
const link = path.join(root, 'reveal.js');
const target = path.join(root, 'node_modules', 'reveal.js');

(async () => {
  try {
    await access(path.join(target, 'dist', 'reveal.css'), constants.R_OK);
  } catch {
    console.error('reveal.js introuvable dans node_modules — lancez : npm install');
    process.exit(1);
  }

  await rm(link, { recursive: true, force: true });
  await symlink(target, link, 'dir');
  console.log('reveal.js → node_modules/reveal.js');
})();
