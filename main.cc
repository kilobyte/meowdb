#include <stdio.h>
#include "meowdb.h"

int main()
{
    meowdb p;

    auto *w = p.writer("foo");
    w->write("foo", 3);
    delete w;

    auto *r = p.reader("foo");
    std::vector<char> str;
    r->read_all(str);
    printf("%.*s\n", (int)str.size(), &str[0]);
    delete r;
    
    return 0;
}
