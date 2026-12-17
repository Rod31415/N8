SRCS= $(filter-out esm.cpp obj.cpp, $(wildcard *.cpp))
BINS=$(SRCS:.cpp=.exe)

CC=C:\MinGW64\bin\g++

ARGS := $(addprefix ../asm/,$(MAKECMDGOALS))
all: $(BINS) esm.exe
	.\assembly.exe
%.exe: %.cpp
	$(CC) .\$< -o .\$@ -std=c++14

esm.exe: esm.cpp obj.cpp
	$(CC) esm.cpp obj.cpp -o esm.exe -std=c++14

.PHONY: esm emu clean

esm:
	.\esm.exe $(addprefix ../asm/,$(filter-out esm,$(MAKECMDGOALS)))

%.esm:
	@:

%.c:
	compiler.exe ../highlanguage/$@
emu:
	emulator.exe


clean:
	rm $(BINS)
