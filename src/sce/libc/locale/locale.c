#include <stdlib.h>
#include <string.h>
#include <reent.h>
#include <locale.h>

int __mb_cur_max __attribute__((aligned(8))) = 1;

static const struct lconv lconv = {
    ".",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    127,
    127,
    127,
    127,
    127,
    127,
    127,
    127,
};

char *_setlocale_r(struct _reent *data, int category, const char *locale) {
    if (locale == 0) {
        goto no_check;
    }
    if (strcmp(locale, "C") == 0) {
        goto found;
    }
    if (strcmp(locale, "") != 0) {
        return 0;
    }
found:
    data->current_category = category;
    data->current_locale = locale;
no_check:
    return "C";
}

struct lconv *_localeconv_r(struct _reent *data) {
    return (struct lconv *)&lconv;
}

char *setlocale(int category, const char *locale) {
    return _setlocale_r(_impure_ptr, category, locale);
}

struct lconv *localeconv(void) {
    return _localeconv_r(_impure_ptr);
}
