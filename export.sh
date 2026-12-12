mkdir -p export/mul32
cp 1.png numbers.png export/mul32/
cp level_output_4.adofai export/mul32/level.adofai
rm -f export/mul32.zip
7z a export/mul32.zip export/mul32/

mkdir -p export/mul32_src
cp -r lib api.h 1.png numbers.png level.adofai export/mul32_src/
sed 's/level_output_4/level_output/g' main4.cpp > export/mul32_src/main.cpp
cp level_output_4.adofai export/mul32_src/level_output.adofai
rm -f export/mul32_src.zip
7z a export/mul32_src.zip export/mul32_src/
