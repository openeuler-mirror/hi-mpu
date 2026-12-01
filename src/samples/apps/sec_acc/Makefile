LIBS =  -lhidrv -lsecurec -lsec_acc -lpthread

SRCS1 = sm3_test.c
SRCS2 = sm4_test.c

OBJS1 = sm3_test.o
OBJS2 = sm4_test.o

TARGET = secacc_sm3_test secacc_sm4_test

all: $(TARGET)

secacc_sm3_test: $(OBJS1)
secacc_sm4_test: $(OBJS2)

$(TARGET):
	$(CC) $(CFLAGS) -o $@ $^ $(LIB_DIR) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS1) $(OBJS2) $(TARGET)
	
.PHONY: all clean	