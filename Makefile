# Medical Store Management System - modular build
# Windows (MinGW):  mingw32-make      |  Linux/macOS needs a conio.h replacement
CC     = gcc
CFLAGS = -Wall -Wextra
TARGET = medical_store
OBJS   = module1_auth.o module2_inventory.o module3_purchase.o \
         module4_sales.o module5_reports.o module6_common.o module6_main.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c common.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	-del /Q *.o $(TARGET).exe 2>NUL || rm -f *.o $(TARGET)
