# format all .cpp and .hpp files in the current directory and subdirectories
# except those listed in .clang-format-ignore
for file in $(find . -name "*.hpp" -o -name "*.cpp")
do
    if grep -f .clang-format-ignore -q <<< $file
    then
        echo "Ignoring $file"
        continue
    fi
    echo "Formatting $file"
    clang-format -i $file
done
