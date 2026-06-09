<p align="center">
  <img src="https://capsule-render.vercel.app/api?type=waving&color=0:1a1a2e,100:16213e&height=200&section=header&text=net.c&fontSize=80&fontColor=e0e0e0&animation=fadeIn" alt="net.c" />
</p>

<h3 align="center">
  Minimal HTTP/1.1 Server Library in Pure C
</h3>

<p align="center">
  <img src="https://img.shields.io/badge/language-C-555555?logo=c" alt="C"/>
  <img src="https://img.shields.io/badge/standard-C99-00599C" alt="C99"/>
  <img src="https://img.shields.io/badge/platform-POSIX-000000?logo=posix" alt="POSIX"/>
  <img src="https://img.shields.io/badge/build-Makefile-CC0000" alt="Makefile"/>
  <img src="https://img.shields.io/badge/dependencies-none-brightgreen" alt="No Dependencies"/>
  <img src="https://img.shields.io/badge/license-MIT-yellow" alt="MIT License"/>
  <img src="https://img.shields.io/badge/status-experimental-orange" alt="Experimental"/>
</p>

<p align="center">
  <b>net.c</b> — минималистичный HTTP/1.1 сервер, написанный с нуля на чистом C,<br/>
  без единой внешней зависимости.
</p>

---

## Overview

**net.c** — это лёгкая HTTP-серверная библиотека (и исполняемый файл), реализующая базовый протокол HTTP/1.1, маршрутизацию, поддержку MIME-типов, cookies и статических файлов. Всё написано на чистом C с использованием только стандартной библиотеки и POSIX сокетов.

Проект идеально подходит для изучения внутреннего устройства веб-серверов, встраиваемых систем и сред с ограниченными ресурсами.

---

## Features

- **📦 Zero dependencies** — только libc + POSIX sockets
- **🚀 Single-threaded event loop** — блокирующий `accept()`
- **🔌 Кастомные сокеты** — собственная обёртка над BSD sockets
- **📝 Парсер HTTP/1.1** — метод, путь, заголовки, Content-Length
- **🍪 Cookies** — парсинг и установка
- **📄 MIME-типы** — определение по расширению файла
- **🗂️ Статические файлы** — чтение и отдача с диска
- **🧭 Роутер** — динамическая регистрация маршрутов
- **404** — стандартная страница ошибки

---

## Quick Start

### Build

```bash
git clone https://github.com/kempedron/net_c.git
cd net_c
make
```

### Run

```bash
./server
```

Сервер запустится на `http://localhost:8080`.

### Targets

| Target | Description |
|--------|-------------|
| `make` / `all` | Сборка сервера |
| `make clean` | Очистка (obj/ + server) |
| `make re` | Пересборка (clean + all) |

---

## API

### Registering Routes

```c
#include "router/route.h"

void handle_index(HTTPRequest *req, int client_fd) {
    net_send_response(client_fd, 200, "Hello, World!", MIME_TEXT);
}

int main() {
    handle_func("/", handle_index);
    handle_func("/about", handle_about);
    start_server(8080);
    return 0;
}
```

### Current Routes

| Path | File | Description |
|------|------|-------------|
| `/` | `templates/index.html` | Главная страница |
| `/about` | `templates/about.html` | Страница "О проекте" |
| `/favicon.ico` | `C_ICON.ico` | Иконка сайта |

---

## Architecture

```
main.c
  └── handle_func()  ─────────────▶  router/route.c
  └── start_server() ─────────────▶  core/server.c
                                        │
                              ┌─────────┴─────────┐
                              ▼                   ▼
                        core/socket.c        core/http.c
                        (bind/listen/         (parse request,
                         accept/send)          get headers)
                              │
                              ▼
                        core/response.c
                        (build response,
                         send file, 404)
```

### Module Overview

| Module | File(s) | Responsibility |
|--------|---------|---------------|
| **Socket** | `core/socket.c/.h` | `net_listen()`, `net_accept()`, `net_send_data()`, `net_close()` |
| **HTTP** | `core/http.c/.h` | `parse_http_request()`, `get_header_value()`, `get_cookie()`, `build_cookie_string()` |
| **Response** | `core/response.c/.h` | `net_send_response()`, `net_send_file()`, `send_404()`, `get_mime_type()` |
| **Router** | `router/route.c/.h` | `handle_func()`, `handle_request()` — динамический реестр маршрутов |

---

## Project Structure

```
net_c/
├── main.c                 # Точка входа, регистрация маршрутов
├── config.h               # Макросы (BUFFER_SIZE, BACKLOG, ...)
├── Makefile               # Система сборки
│
├── core/
│   ├── socket.c           # Обёртка над POSIX сокетами
│   ├── socket.h
│   ├── http.c             # Парсинг HTTP-запросов
│   ├── http.h
│   ├── response.c         # Формирование ответов
│   └── response.h
│
├── router/
│   ├── route.c            # Динамический роутер
│   └── route.h
│
├── templates/
│   ├── index.html         # Главная страница
│   └── about.html         # Страница "О проекте"
│
├── obj/                   # Объектные файлы (сборка)
└── server                 # Исполняемый файл
```

---

## Configuration

Настройки в `config.h`:

```c
#define MAX_PATH     256    // Максимальная длина пути
#define MAX_METHOD   8      // Максимальная длина HTTP-метода
#define BUFFER_SIZE  2048   // Размер буфера чтения
#define BACKLOG      10     // Размер очереди соединений (listen)
```

---

## Build Details

| Variable | Value |
|----------|-------|
| Compiler | `gcc` |
| Flags | `-g -Wall -Wextra -I.` |
| Standard | C99/C11 |
| Output | ELF 64-bit binary `server` |

---

## Limitations

- ⚠️ Single-threaded — один запрос в единицу времени
- ⚠️ Нет keep-alive — каждое соединение закрывается после ответа
- ⚠️ Нет HTTPS/TLS
- ⚠️ Нет поддержки HTTP/2
- ⚠️ Минимальная обработка ошибок

---

## Roadmap

- [x] Базовый HTTP/1.1 сервер
- [x] Разбор запросов (метод, путь, заголовки)
- [x] MIME-типы
- [x] Cookies
- [x] Роутер с динамическими маршрутами
- [ ] HTTP Keep-Alive
- [ ] Многопоточность / thread pool
- [ ] Directory listing
- [ ] CGI support
- [ ] TLS/SSL

---

## License

Распространяется под лицензией **MIT**. См. файл [LICENSE](LICENSE) для получения дополнительной информации.

---

<p align="center">
  Made with ❤️ by <a href="https://github.com/kempedron">kempedron</a>
</p>

<p align="center">
  <img src="https://capsule-render.vercel.app/api?type=waving&color=0:16213e,100:1a1a2e&height=120&section=footer" />
</p>
