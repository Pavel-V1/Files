#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <getopt.h>
#include <ctype.h>


int main(int argc, char *argv[])
{
    char *local_error_message = "usage: prntxt -n|--number <N> [-t|--timeout [<T>]] -- <TEXT>\n";
    int number = 0;
    int has_number = 0;
    unsigned int timeout = 0;

    struct option longopts[] =
	{
		{
			.name = "number",
			.has_arg = required_argument,
			.flag = NULL,
			.val = 'n'
		},
		{
			.name = "timeout",
			.has_arg = optional_argument,
			.flag = NULL,
			.val = 't'
		},
        {
        }
    };

    while (1)
    {
        int c = getopt_long(argc, argv, "n:t::", longopts, NULL);
        if (c == -1)
		{
			break;
        }
        switch (c)
		{
			case 'n':
				number = atoi(optarg);
                if (number <= 0)
                {
                    fprintf(stderr, "Error: invalid number '%s'\n%s", optarg, local_error_message);
                    return 1;
                }
                has_number = 1;
				break;
			case 't':
                if (optarg)
                {
                    timeout = (unsigned int)atoi(optarg);
                }
                else if (optind < argc)
                {
                    char *t_param = argv[optind];
                    if (t_param[0] != '-')
                    {
                        timeout = (unsigned int)atoi(t_param);
                        optind++;
                    }
                    else if (isdigit((unsigned char)t_param[1]))
                    {
                        fprintf(stderr, "Error: invalid number '%s'\n%s", t_param, local_error_message);
                        return 1;
                    }
                }
                else
                {
                    timeout = 1;
                }
                break;
        }
    }

    if (!has_number || optind >= argc)
    {
        fprintf(stderr, "Error: missing required arguments\n%s", local_error_message);
        return 1;
    }

    for (int i = 0; i < number; i++)
    {
        for (int j = optind; j < argc; j++)
        {
            printf("%s%s", argv[j], (j < argc - 1) ? " " : "");
        }
        printf("\n");

        if (timeout > 0 && i < number - 1)
        {
            sleep(timeout);
        }
    }

    return 0;
}

// usage: prntxt -n|--number <N> [-t|--timeout [<T>]] -- <TEXT>
// optind - text (--)
