# compiling

spell: clean
	gcc -Wall -Werror -fsanitize=address,undefined -g spell.c get_words.c -o spell

clean:
	rm -f spell

debug:
	gcc -Wall -Werror -fsanitize=address,undefined -g -DDEBUG=1 spell.c get_words.c -o spell



# testing

test1: #standard text file in project directory
	./spell dict.txt test1.txt

test2: #correct spelling in text file
	./spell dict.txt test2.txt

test3: #multiple text files
	./spell dict.txt test3.txt test2.txt test1.txt

test4: #scan directory testDir
	./spell dict.txt testDir

test5: #scan multiple directories
	./spell dict.txt testDir newDir

test6: #test file of edge cases
	./spell dict.txt test6.txt

test7: 
	./spell dict.txt .testSkip newDir test1.txt

testS: #scan directory testDir with suffix .bar
	./spell -s .bar dict.txt testDir

testIN: #stdin input (use Ctrl+Z on Windows or Ctrl+D on LInux or Mac to end input)
	./spell dict.txt