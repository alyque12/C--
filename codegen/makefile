ROOT    := ..
SOURCE  := $(ROOT)/codegen/main.cc 
SOURCE  += $(ROOT)/lexer/lexer.cc
SOURCE  += $(ROOT)/parser/parser.cc
SOURCE  += $(ROOT)/codegen/codegen.cc
CC  := clang++

SDKROOT := /Library/Developer/CommandLineTools/SDKs/MacOSX14.5.sdk

FLAGS   := -g -O3 -std=c++17 -w
FLAGS   += -I $(ROOT)
FLAGS   += `llvm-config --cxxflags`
TARGET  := codegen
LD  := `llvm-config --ldflags --system-libs --libs core`
LD  += `llvm-config --libs bitwriter`

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) -isysroot $(SDKROOT) $(FLAGS) $(SOURCE) -o $(TARGET) -L /opt/homebrew/opt/zstd/lib $(LD)

clean:
	rm -f $(TARGET) *bc