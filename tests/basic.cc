#include <stdio.h>
#include <string.h>
#include "../meowdb.h"
#include "../errors.h"

int main()
{
    {
        meowdb p("basic.mdb", true, true);

        auto *w = p.writer("foo");
        w->write("foo", 3);
        delete w;
    }

    {
        meowdb p("basic.mdb", false);
        auto *r = p.reader("foo");
        std::vector<char> str;
        r->read_all(str);
        ASSERT(str.size() == 3);
        ASSERT(!strcmp(&str[0], "foo"));
        delete r;
    }
    return 0;
}
