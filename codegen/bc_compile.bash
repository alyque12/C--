BT=$1
TARGET=$(echo $BT | cut -d'.' -f 1)
LBT="${TARGET}.linked.bc"
LL="${TARGET}.ll"
O="${TARGET}.o"

SDKROOT="/Library/Developer/CommandLineTools/SDKs/MacOSX15.4.sdk"
TARGET_TRIPLE="arm64-apple-darwin"

llvm-dis $BT -o $LL
llvm-link $BT util/print.bc -o $LBT
llc -filetype=obj -mtriple="$TARGET_TRIPLE" "$LBT" -o "$O"
clang -isysroot "$SDKROOT" $O -o $TARGET
