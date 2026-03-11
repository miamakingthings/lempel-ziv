# Lempel-Ziv Compressor and Decompressor
The program encode.c takes input from the infile and compresses it into the
outfile.
The program decode.c takes input from the infile and decompresses it into the
outfile.

## Build

	$ make
	$ make all


## Running

	$ ./encode
	$ ./decode

## Cleaning

	$ make clean

## Formatting

	$ make format

## Command line options

	-i: Sets the file that the input will be read from. Default is stdin.
	-o: Sets the file that the output will go into. Default is stdout.
	-v: Activates verbose

## scan-build

	No errors reported by scan-build
