/*
 * Simplified ex3 version
 */
#include <stdio.h>
#include <string.h>
#include <getopt.h>
#include <stdbool.h>
#include <sys/sysinfo.h>
#include <stdlib.h>

#define STR_MAX 1024
#define PARAMETER_BUFFER_SIZE 16

typedef enum {
  PARAM_VERBOSE, /* Verbose parameter */
  PARAM_DATA_SOURCE, /* Data source parameter */
  PARAM_TEMP_DIR, /* Temp directory parameter */
  PARAM_OUTPUT_FILE, /* Output file parameter */
  PARAM_CPU_MULT, /* CPU multiplier parameter */
} parameter_id_t;

typedef union {
  long long int_param; // For CPU mult
  bool flag_param; // For verbose
  char str_param[STR_MAX]; // For path: data, temp dir & output
} data_wrapper_t;

typedef struct {
  parameter_id_t parameter_type;
  data_wrapper_t parameter_value;
} parameter_t;

void print_config(parameter_t *config) {
  printf("Verbose mode is %s\n", config[0].parameter_value.flag_param ? "on" : "off");
  printf("Data source is located at path %s\n", config[1].parameter_value.str_param);
  printf("Temporary files will be located at path %s\n", config[2].parameter_value.str_param);
  printf("Output file path is %s\n", config[3].parameter_value.str_param);
  printf("%d tasks will run in parallel\n", get_nprocs()*config[4].parameter_value.int_param);
}

int main(int argc, char *argv[]) {
  parameter_t my_parameters[PARAMETER_BUFFER_SIZE];
  int opt=0, parameters_count=0; // Increment when receiving a param
  parameter_t default_parameters[] = {
    {.parameter_type=PARAM_VERBOSE, .parameter_value.flag_param=false},
    {.parameter_type=PARAM_DATA_SOURCE, .parameter_value.str_param=""},
    {.parameter_type=PARAM_TEMP_DIR, .parameter_value.str_param="./temp"},
    {.parameter_type=PARAM_OUTPUT_FILE, .parameter_value.str_param=""},
    {.parameter_type=PARAM_CPU_MULT, .parameter_value.int_param=2},
  };
  int default_parameters_count = sizeof(default_parameters) / sizeof(parameter_t);
  
  struct option my_opts[] = {
    {.name="verbose",.has_arg=0,.flag=0,.val='v'},
    {.name="cpu-multiplier",.has_arg=1,.flag=0,.val='c'},
    {.name="data-source",.has_arg=1,.flag=0,.val='d'},
    {.name="temporary-directory",.has_arg=1,.flag=0,.val='t'},
    {.name="output-file",.has_arg=1,.flag=0,.val='o'},
    {.name=0,.has_arg=0,.flag=0,.val=0}, // last element must be zero
  };
  while((opt = getopt_long(argc, argv, "", my_opts, NULL)) != -1) {
    switch (opt) {
      case 'v':
        default_parameters[0].parameter_value.flag_param = true;
        break;
              
      case 'c':
        default_parameters[4].parameter_value.int_param = strtoul(optarg, NULL, 10); // TODO: check value
        break;
                
      case 'd':
        strcpy(default_parameters[1].parameter_value.str_param, optarg);
        break;
                
      case 't':
        strcpy(default_parameters[2].parameter_value.str_param, optarg);
        break;
                
      case 'o':
        strcpy(default_parameters[3].parameter_value.str_param, optarg);
        break;
    }
  }

  print_config(default_parameters);

  return 0;
}
