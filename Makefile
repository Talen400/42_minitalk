CLIENT = client
SERVER = server

SRCDIR_CLIENT = src/client/
SRCDIR_SERVER = src/server/
ODIR = obj/
IDIR = inc/

SRC_CLIENT = $(wildcard $(SRCDIR_CLIENT)*.c)
SRC_SERVER = $(wildcard $(SRCDIR_SERVER)*.c)

OBJ_CLIENT = $(SRC_CLIENT:%.c=$(ODIR)%.o)
OBJ_SERVER = $(SRC_SERVER:%.c=$(ODIR)%.o)

CC = cc
CFLAGS = -I$(IDIR)

DEBUG ?= 0
ifeq ($(DEBUG), 1)
        CFLAGS += -g2 -O0
endif

RM = rm -f
RMDIR = rm -rf

.PHONY: all clean fclean re

all: $(CLIENT) $(SERVER)

$(ODIR):
	@mkdir -p $(ODIR)$(SRCDIR_CLIENT)
	@mkdir -p $(ODIR)$(SRCDIR_SERVER)

$(ODIR)%.o: %.c | $(ODIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(CLIENT): $(OBJ_CLIENT)
	$(CC) $(CFLAGS) $^ -o $@

$(SERVER): $(OBJ_SERVER)
	$(CC) $(CFLAGS) $^ -o $@

cleanobj:
	$(RM) $(OBJ_CLIENT) $(OBJ_SERVER)

cleanobjdir: cleanobj
	$(RMDIR) $(ODIR)

clean: cleanobjdir

fclean: clean
	$(RM) $(CLIENT) $(SERVER)

re: fclean all
