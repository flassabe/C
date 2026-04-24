#include <stdio.h>

#define MASK 0x7f // Index mask from 0 to 127, i.e. 128 elements
#define BUFFER_SIZE 128
unsigned char read_index = 0;
unsigned char write_index = 0;
char circular_buffer[BUFFER_SIZE];

int write_char(char c);
int read_char(char *c);

int main(int argc, char *argv[]) {
	int current_char;
	char cr;
	while ((current_char = fgetc(stdin)) != -1) {
		char c = (char) current_char;
		if (write_char(c) != 1) {
			while (read_char(&cr) != 0)
				putchar(cr);
			write_char(c);
		}
	}
	while (read_char(&cr) != 0)
		putchar(cr);
  return 0;
}

/*!
 * \brief function write_char writes c to circular buffer unless it is full
 * \param c the character to be appended to circular buffer
 * \return 1 if insertion is successful, 0 if buffer is full
 */
int write_char(char c) {
	if (((write_index+1) & MASK) == (read_index & MASK))
		return 0;
	circular_buffer[write_index & MASK] = c;
	++write_index;
  return 1;
}

/*!
 * \brief function read_char reads a character from circular
 * \param c a pointer to the character to be read
 * \return 1 if successful, 0 if buffer is empty
 */
int read_char(char *c) {
	if ((write_index & MASK) == (read_index & MASK))
		return 0;
	*c = circular_buffer[read_index & MASK];
	++read_index;
  return 1;
}

