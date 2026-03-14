# Компилятор
CXX = g++

# Флаги компиляции
# -std=c++17: современный стандарт C++
# -Wall -Wextra: включение предупреждений
# -O2: оптимизация кода
# -fexec-charset=UTF-8: гарантия корректной работы с UTF-8 (русский язык)
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -fexec-charset=UTF-8

# Флаги линковщика
# -lws2_32: библиотека Windows Sockets
# -pthread: поддержка многопоточности
LDFLAGS = -lws2_32 -pthread

# Целевые файлы
TARGETS = server.exe client.exe

# Фиктивные цели
.PHONY: all clean

# Цель по умолчанию
all: $(TARGETS)

# Правило для сервера
server.exe: server.cpp
	$(CXX) $(CXXFLAGS) -o $@ $< $(LDFLAGS)

# Правило для клиента
client.exe: client.cpp
	$(CXX) $(CXXFLAGS) -o $@ $< $(LDFLAGS)

# Очистка проекта
clean:
	rm -f *.exe