/* An unnamed parameter of function type is adjusted to a pointer (bug #3358). */
#ifdef TEST1
int f8(int (int), int);
int f8(int (*)(int), int);
#endif
