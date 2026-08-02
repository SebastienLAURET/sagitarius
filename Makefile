CXX=g++
CXXFLAGS=-W -Wall -Werror -std=c++11 -MMD -MP
LDFLAGS=-lsfml-graphics -lsfml-window -lsfml-system

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
SFML_PREFIX := $(shell for p in "$$(brew --prefix sfml@2 2>/dev/null)" \
	"$$(brew --prefix sfml 2>/dev/null)" "$$(brew --prefix 2>/dev/null)"; do \
	if [ -d "$$p/include/SFML" ]; then echo "$$p"; break; fi; done)
ifneq ($(SFML_PREFIX),)
CXXFLAGS += -isystem $(SFML_PREFIX)/include
LDFLAGS += -L$(SFML_PREFIX)/lib
endif
endif

NAME=test

SRC_FOLDER=./src
FILE=${SRC_FOLDER}/planet.cpp \
	${SRC_FOLDER}/player.cpp \
	${SRC_FOLDER}/Univairse.cpp \
	${SRC_FOLDER}/ViewFinder.cpp \
	${SRC_FOLDER}/Arrow.cpp \
	${SRC_FOLDER}/main.cpp

OBJ=$(FILE:.cpp=.o)
DEP=$(FILE:.cpp=.d)

all: $(NAME)

${NAME}: $(OBJ)
	$(CXX) $(OBJ) -o $(NAME) $(LDFLAGS)

clean:
	rm -f $(OBJ) $(DEP)

fclean: clean
	rm -f $(NAME)

re: fclean all

-include $(DEP)

.PHONY: clean fclean all re
