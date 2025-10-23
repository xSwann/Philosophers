# Nom de l’exécutable
NAME = philo

# Compilateur et flags
CC     = gcc
CFLAGS = -Wall -Wextra -Werror -pthread -g3

# Répertoires
SRC_DIR = src
OBJ_DIR = obj

# Sources et objets (liste explicite)
SRCS = $(SRC_DIR)/main.c \
       $(SRC_DIR)/init.c \
	   $(SRC_DIR)/routine.c \
	   $(SRC_DIR)/routine_utils.c \
	   $(SRC_DIR)/monitoring.c \
	   $(SRC_DIR)/threads.c \
       $(SRC_DIR)/utils.c

OBJS = $(OBJ_DIR)/main.o \
       $(OBJ_DIR)/init.o \
	   $(OBJ_DIR)/routine.o \
	   $(OBJ_DIR)/routine_utils.o \
	   $(OBJ_DIR)/monitoring.o \
	   $(OBJ_DIR)/threads.o \
       $(OBJ_DIR)/utils.o

# Règle par défaut
all: $(NAME)

# Édition des liens
$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

# Création du dossier obj si nécessaire
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Compilation des .c en .o (règle générique sans wildcard)
$(OBJ_DIR)/main.o: $(SRC_DIR)/main.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/init.o: $(SRC_DIR)/init.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/utils.o: $(SRC_DIR)/utils.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/routine.o: $(SRC_DIR)/routine.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/routine_utils.o: $(SRC_DIR)/routine_utils.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/monitoring.o: $(SRC_DIR)/monitoring.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/threads.o: $(SRC_DIR)/threads.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage des objets
clean:
	rm -rf $(OBJ_DIR)

# Nettoyage complet
fclean: clean
	rm -f $(NAME)

# Rebuild complet
re: fclean all

.PHONY: all clean fclean re
