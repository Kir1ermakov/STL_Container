CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2 -g
LDFLAGS = -lgtest -pthread
TARGET = test_skiplist
SOURCES = test_skiplist_gtest.cpp
HEADERS = SkipList.h

.PHONY: clean test help docs open-docs clean_docs

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES) $(LDFLAGS)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o

clean_docs:
	rm -rf docs/

docs: Doxyfile
	@if ! command -v doxygen >/dev/null 2>&1; then \
		echo "ОШИБКА: Doxygen не установлен!"; \
		echo "Установите его командой:"; \
		echo "  sudo apt-get install doxygen (Ubuntu/Debian)"; \
		echo "  sudo yum install doxygen (CentOS/RHEL)"; \
		exit 1; \
	fi
	@mkdir -p docs/html docs/latex
	doxygen Doxyfile
	@echo "Документация сгенерирована в директории docs/html/"
	@echo "Для просмотра выполните: make open-docs"

open-docs: docs/html/index.html
	@if [ ! -f docs/html/index.html ]; then \
		echo "Документация не найдена. Сначала выполните: make docs"; \
		exit 1; \
	fi
	@echo "Открываю документацию в браузере..."
	@xdg-open docs/html/index.html 2>/dev/null || \
	 gnome-open docs/html/index.html 2>/dev/null || \
	 kde-open docs/html/index.html 2>/dev/null || \
	 open docs/html/index.html 2>/dev/null || \
	 (echo "Не удалось открыть браузер автоматически."; \
	  echo "Откройте вручную: $$(pwd)/docs/html/index.html")

help:
	@echo "Доступные команды:"
	@echo "  make test     - собрать и запустить тесты"
	@echo "  make docs     - сгенерировать Doxygen документацию"
	@echo "  make open-docs - открыть документацию в браузере"
	@echo "  make clean    - удалить скомпилированные файлы"
