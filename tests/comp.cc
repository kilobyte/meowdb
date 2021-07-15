#include <stdio.h>
#include <string.h>
#include "../meowdb.h"
#include "../errors.h"

#define PLEN 1048576
static uint64_t pat[PLEN];

int main()
{
    for (int i = 0; i < PLEN; i++)
        pat[i] = i;

    {
        meowdb p("comp.mdb", true, true);

        auto *w = p.writer("foo");
        w->write(pat, sizeof(pat));
        delete w;
    }

    {
        meowdb p("comp.mdb", false);
        auto *r = p.reader("foo");
        std::vector<char> str;
        r->read_all(str);
        ASSERT(str.size() == sizeof(pat));
        ASSERT(!memcmp(&str[0], pat, sizeof(pat)));
        delete r;
    }
    return 0;
}
