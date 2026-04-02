# Переменные компилятора
CC = gcc
CFLAGS = -g -Wall -Wextra -I.

# Названия папок
SRC_DIRS = . core router
OBJ_DIR = obj

# Автоматический поиск всех .c файлов во всех указанных папках
SRCS = main.c core/http.c core/response.c core/server.c core/socket.c router/route.c
# Превращаем пути .c файлов в пути .o файлов в папке obj/
OBJS = $(SRCS:%.c=$(OBJ_DIR)/%.o)

# Имя итогового файла
TARGET = server

# Правило по умолчанию
all: $(TARGET)

# Сборка исполняемого файла
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
	@echo "--------------------------------------"
	@echo "Сборка завершена успешно: ./$(TARGET)"
	@echo "--------------------------------------"

# Правило для компиляции объектных файлов (.o)
$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Очистка проекта
clean:
	rm -rf $(OBJ_DIR) $(TARGET)
	@echo "Проект очищен."

# Пересборка с нуля
re: clean all

.PHONY: all clean re
