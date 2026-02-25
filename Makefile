SRCS = sarc-test.c sarc.c list.c
OBJS = $(SRCS:%.c=%.o)

CPPFLAGS = -I. -D__EXTENSIONS__
CFLAGS = -g -std=c99
CC = gcc
LDFLAGS = -lumem

CTFCONVERT = /ws/smartos-live/projects/illumos/usr/src/cmd/ctfconvert/ctfconvert

sarc-test: $(OBJS)
	$(CC) -g -o $@ $(CFLAGS) $(OBJS) $(LDFLAGS)
	$(CTFCONVERT) -l VERSION $@

clean:
	-rm -f $(OBJS) sarc-test
