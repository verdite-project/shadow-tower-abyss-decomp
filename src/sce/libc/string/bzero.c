void bzero(void *b, unsigned int length) {
    char *ptr = (char *)b;

    while (length--) {
        *ptr++ = 0;
    }
}
