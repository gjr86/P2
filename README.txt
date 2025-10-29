Names: 
   Angelo Maniacci - amm928
   Gabriel Rodriguez - gjr86

Test Plans:
    The 9 tests we have all aim to either test a main function of spell.c or an edge case.
    The purpose of these tests is to check if spell.c can handle the format "./spell [-s suffix] dictionary [files and/or directories to be scanned]" and to assure that case-sensitivity, special characters, digits, and other edge cases are handled.

Descriptions: 
    Test 1 is meant to represent a typical text file of normal words and scentences with spelling errors.
    Test 2 uses spelling that comes from dict.txt exclusively to show a successful spelling.
    Test 3 checks if multiple files are scanned when they are put in the same call.
    Test 4 checks if the directory and subdirectory scanner works as well as if the skip functions work.
    Test 5 checks if multiple directories can be checked in one call.
    Test 6 makes sure edge cases like digits and punctuation work (capitalization was present in others but is also tested here).
    Test 7 makes sure that files and directories can both be checked in the same call.
    Test S uses the scan function to skip everything but the suffix provided, which in this case is 2 files in testDir.
    Test IN allows for a test with StdIn input checks. Use Ctrl+D to exit StdIn input on Linux or MacOS and Ctrl+Z to exit StdIn on WindowsOS.

Design Notes: 
    dict.txt is an example dictionary that holds some basic words and some edge case tests so we don't have to use any other dictionary files for testing.
    Most tests come back with errors from spell.c (failed spellcheck) so that the program prints something so it's visible in the console as to what is going on in each test and to show that the location data from the file in the print is accurate
    test2.txt and test6.txt pass with dict.txt as the dictionary, so they will not print anything when called alone
    test[1-3].txt are meant to be simple text file examples
    testDir, testSubDir, and .testSkip are designed so test4 will show that we are recursively checking and reading all subdirectories unless the file or directory starts with "."
    All parts of test4 are example text files meant to show the checking of a directory and its subdirectories
    newDir is a seperate example of a directory which will be checked in the same call with another directory and with another file
    Both parts of testS are to show that the directory parse will skip prefixes that aren't described in the function call and will still skip files or directories that start with "."
    .skip.txt, .testSkip, and test4Part4 will not be shown by prints in any tests because they start with "." (test4Part4 and .skip.txt can be checked if explicitly if pathed to directly)
