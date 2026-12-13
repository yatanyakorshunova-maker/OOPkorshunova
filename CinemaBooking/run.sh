#!/bin/bash

cd "$(dirname "$0")" || exit 1

echo "=================================="
echo "       CINEMA BOOKING"
echo "=================================="

echo "Сборка C++ проекта..."

cmake -S . -B build || exit 1
cmake --build build -j"$(nproc)" || exit 1

if [ ! -f ".venv/bin/activate" ]; then
    echo "Не найдено виртуальное окружение .venv"
    echo "Создай его командой: python3 -m venv .venv"
    exit 1
fi

source .venv/bin/activate

echo "Запуск C++ сервера..."

./build/CinemaBooking &
SERVER_PID=$!

cleanup() {
    echo ""
    echo "Остановка Cinema Booking..."
    kill "$SERVER_PID" 2>/dev/null
    wait "$SERVER_PID" 2>/dev/null
}

trap cleanup EXIT INT TERM

sleep 2

if ! kill -0 "$SERVER_PID" 2>/dev/null; then
    echo "C++ сервер не запустился."
    exit 1
fi

echo "Запуск Streamlit..."
streamlit run frontend/app.py
