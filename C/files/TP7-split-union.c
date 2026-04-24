#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define STR_MAX 50
#define PARAMETER_BUFFER_SIZE 16

typedef enum {
  IS_INT, /* Data is integer or derived */
  IS_DEC, /* Data is float or double */
  IS_STRING /* Data is a string */
} e_data_type;

typedef union {
  long long integer;
  double decimal;
  char str[STR_MAX];
} data_wrapper;

typedef struct {
  e_data_type data_type;
  data_wrapper data;
} s_any_data;

bool is_integer(char *v) {
	char *endptr;
	int int_v = strtol(v, &endptr, 10);
	if (*endptr != '\0')
		return false;
	return true;
}

bool is_double(char *v) {
	char *endptr;
	double double_v = strtod(v, &endptr);
	if (*endptr != '\0')
		return false;
	return true;
}

void display_parameter(s_any_data *data) {
	switch (data->data_type) {
		case IS_INT:
		printf("%lld\n", data->data.integer);
		break;
		case IS_DEC:
		printf("%lf\n", data->data.decimal);
		break;
		default:
		printf("%s\n", data->data.str);
	}
}

int main(int argc, char *argv[]) {
  s_any_data my_parameters[PARAMETER_BUFFER_SIZE];
	if (argc != 2) {
		printf("Usage: %s CSV_string\n", argv[0]);
		return 1;
	}

	char *current_field = strtok(argv[1], ";");
	int i = 0;

	while (current_field && i < PARAMETER_BUFFER_SIZE) {
		if (is_integer(current_field)) {
			my_parameters[i].data_type = IS_INT;
			my_parameters[i].data.integer = strtol(current_field, NULL, 10);
		} else if (is_double(current_field)) {
			my_parameters[i].data_type = IS_DEC;
			my_parameters[i].data.decimal = strtod(current_field, NULL);
		} else { // String
			my_parameters[i].data_type = IS_STRING;
			strncpy(my_parameters[i].data.str, current_field, STR_MAX);
			my_parameters[i].data.str[STR_MAX-1] = '\0';
		}
		display_parameter(&my_parameters[i]);
		++i;
		current_field = strtok(NULL, ";");
	}
  return 0;
}

