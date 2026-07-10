ROOT	:= ../../../opt
SOURCE	:= $(ROOT)/peephole/remove_redundant/main.cc 
CC	:= clang++
FLAGS	:= -g -O3 -std=c++17 -w 
FLAGS	+= -I $(ROOT)
FLAGS	+= `llvm-config --cxxflags`
TARGET	:= main
LD	:= `llvm-config --ldflags --system-libs --libs core passes`
LD	+= `llvm-config --libs bitwriter`

SDKROOT := /Library/Developer/CommandLineTools/SDKs/MacOSX14.5.sdk

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) -isysroot $(SDKROOT) $(FLAGS) $(SOURCE) -o $(TARGET) -L /opt/homebrew/opt/zstd/lib $(LD)
clean:
	rm -f $(TARGET)
