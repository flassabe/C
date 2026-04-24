// malloc used only for local, known-size storage:
// useless -> use a local variable instead
// Also, tab was never freed, therefore leaking 16 bytes per function call
int generate_code() {
  int tab[4];
	int code = 0;
	for (int i=0; i<4; ++i)
		tab[i] = rand();
	code = (code << 8) ^ (tab[i] >> 8);
	return code;
}
// Actually, tab is useless:
int generate_code() {
  int code = 0;
  for (int i=0; i<4; ++i) {
    int val = rand();
    code = (code << 8) ^ (tab[i] >> 8);
  }
  return code;
}
