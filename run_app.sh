#!/usr/bin/env bash
set -e

cd "$(dirname "$0")"

echo "=================================================="
echo "  CattleGuard - Smart Livestock IoT Launcher"
echo "=================================================="

if ! command -v node >/dev/null 2>&1 || ! command -v npm >/dev/null 2>&1; then
  echo "[ERROR] Node.js and npm are required. Install Node.js v18+ from https://nodejs.org/"
  exit 1
fi

if [ ! -f ".env" ] && [ -f ".env.example" ]; then
  echo "[INFO] Creating .env from .env.example..."
  cp .env.example .env
fi

if [ ! -d "node_modules" ]; then
  echo "[INFO] Installing dependencies (first-time setup)..."
  npm install
fi

echo "[INFO] Starting CattleGuard on http://localhost:5173/ ..."
(
  for _ in $(seq 1 40); do
    if curl -s -o /dev/null http://localhost:5173/; then
      if command -v xdg-open >/dev/null 2>&1; then
        xdg-open "http://localhost:5173/" >/dev/null 2>&1 || true
      elif command -v open >/dev/null 2>&1; then
        open "http://localhost:5173/" >/dev/null 2>&1 || true
      fi
      break
    fi
    sleep 0.5
  done
) &

npm run dev -- --host
