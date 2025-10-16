#include <stdio.h>
#include "strlst.h"
#include <string.h>
#include "args.h"
#include "errors.h"
#include "dir.h"

int main(int argc, char **argv) {
    args_t args = {0};
    int ret = retrieve_args(&args, &argv[1], argc - 1);
    if (ret > 0)
        printf("Error: %s\n", STRERROR(ret));
    for (size_t i = 0; i < args.path_count; i++)
    {
        list_dir_content(args.pathnames[i], args.flags, args.flags & OPT_RMIN);
    }
    
    return 0;
}
