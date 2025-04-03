cc src/cpu/*.c -o cpu-visual -lncurses -DNDEBUG -DVISUAL
cc src/cpu/*.c -o cpu -Ofast -DNDEBUG #-DSTEP
