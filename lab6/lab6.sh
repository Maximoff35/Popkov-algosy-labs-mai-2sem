#!/bin/bash

if [ $# -ne 1 ]; then
    echo "Использование: $0 <каталог>"
    exit 1
fi

if [ ! -d "$1" ]; then
    echo "Ошибка: каталог не существует"
    exit 1
fi

echo "Поддиректории каталога $1:"

find "$1" -mindepth 1 -type d
