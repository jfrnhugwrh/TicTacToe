import fs from 'node:fs';
import path from 'node:path';
import { execFileSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const rootDir = path.join(__dirname, '..');
const publicDir = path.join(rootDir, 'public');

function hasEmscripten() {
  try {
    execFileSync('which', ['em++'], { stdio: 'ignore' });
    return true;
  } catch {
    return false;
  }
}

if (hasEmscripten()) {
  console.log('Emscripten detected — rebuilding WebAssembly artifacts...');
  execFileSync('bash', [path.join(rootDir, 'build.sh')], { cwd: rootDir, stdio: 'inherit' });
}

const requiredFiles = ['index.html', 'tictactoe.js', 'tictactoe.wasm'];
for (const file of requiredFiles) {
  const fullPath = path.join(publicDir, file);
  if (!fs.existsSync(fullPath)) {
    throw new Error(`Missing build artifact: public/${file}`);
  }
  const size = fs.statSync(fullPath).size;
  if (size === 0) {
    throw new Error(`Build artifact is empty: public/${file}`);
  }
  console.log(`Verified public/${file} (${size} bytes)`);
}

console.log('Build check passed.');
