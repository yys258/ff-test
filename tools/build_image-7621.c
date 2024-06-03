#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//#if defined(HAVE_FFHTTPD)
#define TRX_MAX_LEN     0x1900000
//#elif defined(HAVE_SMTGW)
//#define TRX_MAX_LEN	0x1540000
//#else
//#define TRX_MAX_LEN     0x1540000
//#endif

#define ALIGN 4096
int main(int argc, char **argv)
{
    FILE *out = NULL;
    FILE *in_root = NULL;
    FILE *in_fs = NULL;
    char *buf = NULL;
    int n_root = 0;
    int n_fs = 0;
    int n_write = 0;

    if ((buf = malloc(2 * TRX_MAX_LEN)) == NULL)
    {
	fprintf(stderr, "malloc failed\n");
	return EXIT_FAILURE;
    }
    memset(buf, 0, TRX_MAX_LEN);
    if ((in_root = fopen(argv[1], "r")) == NULL)
    {
	perror(argv[1]);
	return EXIT_FAILURE;
    }

    n_root = fread(buf, 1, TRX_MAX_LEN, in_root);
    n_root = (n_root + 4096 - 1)&(-4096);
    if (!feof(in_root))
    {
	perror(argv[1]);
	return EXIT_FAILURE;
    }


    fclose(in_root);
    if ((in_fs = fopen(argv[2], "r")) == NULL)
    {
	perror(argv[2]);
	return EXIT_FAILURE;
    }

#if 1 //arrow changed for 7620
    n_fs = fread(buf + n_root, 1, TRX_MAX_LEN, in_fs);
#else
    n_fs = fread(buf + 0x200000, 1, TRX_MAX_LEN, in_fs);
#endif
    n_fs = (n_fs + 4096 - 1) &(-4096);
    if ((out = fopen("uimage.flash", "w+")) == NULL)
    {
	perror("uimage.flash");
	return EXIT_FAILURE;
    }

   // n_write = fwrite(buf, /*n_root*/ 0x200000 + n_fs, 1, out);
    n_write = fwrite(buf, n_root + n_fs, 1, out);
    fflush(out);
    fclose(out);
    return EXIT_SUCCESS;
}




