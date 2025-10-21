# Инструкция

## Установка зависимостей

**Linux (рекомендуется):**

```bash
sudo apt-get install libgdal-dev cmake build-essential
```

**macOS:**

```bash
brew install gdal cmake
```

**Windows:**

```bash
choco install gdal cmake
```

### Проверить установку GDAL:

```bash
gdalinfo --version
```

make build    - Build project
make run      - Build and run
make clean    - Clean build files

## Сборка проекта

Через [Makefile](Makefile) 

**Build project**
```bash
make build
```

**Build & run**
```bash
make run
```

**Clean build files**
```bash
make clear
```

## Данные

- Конфигурация лежит в файле [config.json](config.json)
- Входные данные в [input.geojson](data/input.geojson)
- Выходные данные в [output_*.geojson](data/.)