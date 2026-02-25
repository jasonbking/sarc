SRCS = sarc.c sarc_stub.c
OBJS = $(SRCS:%.c=%.o)
CPPFLAGS = -I..
CFLAGS = -std=c99 -fpic
LDFLAGS = -shared
CC = gcc

sarc.so: $(OBJS)
	$(CC) -o $@ $(LDFLAGS) $(OBJS) 
