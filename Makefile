CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra

ifeq ($(OS),Windows_NT)
    EXE    := .exe
    PYTHON ?= python
else
    EXE    :=
    PYTHON ?= python3
endif

ifeq ($(shell echo "ok"),"ok")
    ESTILO := cmd
else
    ESTILO := sh
endif

TARGET := bb$(EXE)
SRCS   := $(wildcard *.cpp)
HDRS   := $(wildcard *.hpp)
ARGS   ?=
GRUPO  ?=
CASO   ?=

ifeq ($(ESTILO),cmd)
    APAGAR = if exist $(TARGET) del /Q /F $(TARGET)
else
    APAGAR = rm -rf $(TARGET) .casos
endif

ifneq ($(filter caso,$(MAKECMDGOALS)),)
ifeq ($(strip $(CASO)),)
$(error Informe o caso: make caso CASO=b01)
endif
endif

define TEXTO_AJUDA
Comandos:
  make                       compila (g++ -std=c++17 -O2 -Wall -Wextra)
  make run                   compila e roda a bateria de entrada/ comparando com esperado/
  make run GRUPO=A           roda apenas o grupo A (A a D)
  make caso CASO=b01         compila e roda um caso, mostrando a saida do programa
  make caso CASO=b01 ARGS=-t idem, com a arvore no a no
  make casos                 compila e roda os casos da pasta casos/
  make clean                 apaga o executavel e a pasta .casos

Variaveis opcionais:
  ARGS=-t                    argumentos repassados ao programa
  PYTHON=py                  interpretador Python (padrao: python no Windows, python3 no Linux)
endef

.PHONY: all run caso casos clean ajuda help mostrar_ajuda

all: $(TARGET)

$(TARGET): $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

run: $(TARGET)
	$(PYTHON) verificar.py "./$(TARGET) $(ARGS)" $(if $(GRUPO),--grupo $(GRUPO),)

caso: $(TARGET)
	$(PYTHON) verificar.py "./$(TARGET) $(ARGS)" --caso $(CASO) -v

casos: $(TARGET)
	@mkdir -p .casos
	@ln -sfn ../casos .casos/entrada
	@ln -sfn ../casos .casos/esperado
	@ln -sfn ../verificar.py .casos/verificar.py
	$(PYTHON) .casos/verificar.py "./$(TARGET) $(ARGS)"

clean:
	$(APAGAR)

ajuda help:
	@$(MAKE) --no-print-directory -s mostrar_ajuda

mostrar_ajuda:
	$(info $(TEXTO_AJUDA))
