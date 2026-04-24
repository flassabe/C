char *remove_leading_spaces(char *str) {
  if (!str) // If str == NULL, isspace(*str) will crash
    return NULL;
	while (isspace(*str))
		++str;
	return str;
}
