#prerequis : bin/ et build/ existent déjà donc - portable => nécessite @mkdir -p bin et @mkdir -p build 

#Variables
CC		= gcc
CFLAGS	= -Wall -Wextra -Wpedantic -std=c23 -g -MMD -MP 
# MMD fait générer un fichier .d contenant les headers inclus dans les .c
# ca evite de devoir mettre tous les .h comme dependance des cibles .o
# MP ajout de règles fictives pour ne pas casser si un header est supprimé

INC		  = -Iinclude
NAME	  = bin/network_manager
SRC		  = src/device.c src/display.c src/file.c src/main.c src/manager.c src/network.c src/park.c
OBJ		  = $(SRC:src/%.c=build/%.o) # transforme src/main.c en build/main.o, etc.

BIN_DIR   = bin
BUILD_DIR = build

#Règles

# Création des dossiers si absents (une seule fois, ne déclenche pas de recompilations)
$(BIN_DIR) $(BUILD_DIR):
	if not exist $@ mkdir $@

all : $(NAME)

run: $(NAME)
	./$(NAME)
	
#Création exécutable du projet | main target
$(NAME): $(OBJ) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME) 

#Compilation des fichiers sources en fichiers objets (factorisé)
build/%.o : src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@ 

-include $(wildcard build/*.d)
# include équivalent pour Makefile du #include <> en C | le '-': ignore silencieusement si le fichier n'existe pas (premier passage)
# si des fichiers de dépendance existe charge les

.PHONY: clean run

# Nettoyage Windows
clean:
	del /f /q build\*.o build\*.d bin\network_manager.exe