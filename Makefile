# compiling

spell: clean
	gcc -Wall -Werror -fsanitize=address,undefined -g spell.c get_words.c -o spell

clean:
	rm -f spell

debug:
	gcc -Wall -Werror -fsanitize=address,undefined -g -DDEBUG=1 spell.c get_words.c -o spell



# testing

test1:
	./spell dict.txt test1.txt

test2:
	./spell dict.txt test2.txt

test3:
	./spell dict.txt test3.txt test2.txt test1.txt

test4:
	./spell dict.txt

test5:
	./spell dict.txt testDir

test6: 
	./spell -s .bar dict.txt testDir