ROOT	:= ../../../opt
SOURCE	:= $(ROOT)/loop_unroll/tutorial/main.cc 
CC	:= clang++

SDKROOT := /Library/Developer/CommandLineTools/SDKs/MacOSX14.5.sdk

FLAGS	:= -g -O3 -std=c++17 -w 
FLAGS	+= -I $(ROOT)
FLAGS	+= `llvm-config --cxxflags`
TARGET	:= main
LD	:= `llvm-config --ldflags --system-libs --libs core passes`
LD	+= `llvm-config --libs bitwriter`

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) -isysroot $(SDKROOT) $(FLAGS) $(SOURCE) -o $(TARGET) -L /opt/homebrew/opt/zstd/lib $(LD)

clean:
	rm -f $(TARGET)
