#include <stdio.h>
#include <mu/options.h>

extern char **environ;

/* Print a message when an option is found. */
int print_opt(int has_arg, const char *arg,
              void *data, char *err) {
  const char *name = data;
  printf("Found an option/environment variable '%s'", name);
  if (has_arg)
    printf(" with an argument '%s'", arg);
  putchar('\n');
  return 0;
}

int main(int argc, char **argv) {
  int ret;
  MU_OPT options[] = {
    {
     .short_opt       = 'a',
     .long_opt        = "an-option",
     .env_var         = "AN_ENV_VAR",
     .has_arg         = MU_OPT_OPTIONAL,
     .arg_type        = MU_OPT_STRING,
     .callback_string = print_opt,
     .cb_data         = "an option",
     .help            =
     "an option with an equivalent environment variable"
    },
    {
     .short_opt       = 'b',
     .long_opt        = "another-option",
     .has_arg         = MU_OPT_OPTIONAL,
     .arg_type        = MU_OPT_STRING,
     .callback_string = print_opt,
     .cb_data         = "another option",
     .help            =
     "an option without an equivalent environment variable"
    },
    {
     .env_var         = "ANOTHER_ENV_VAR",
     .has_arg         = MU_OPT_OPTIONAL,
     .arg_type        = MU_OPT_STRING,
     .callback_string = print_opt,
     .cb_data         = "another env var",
     .help            =
     "an environment variable without an equivalent option"
    },
    /* So mu_create_help_option knows where to insert the help
       option. */
    { 0 },
    { 0 }       /* So `mu_parse_opts' knows where to stop */
  };

  /* Insert the help option. */
  mu_create_help_option(options, argv[0], NULL,
                        "Parse options and environment variables.",
                        NULL, MU_HELP_BOTH);

  /* Parse the options. */
  ret = mu_parse_opts(argc, argv, environ, options, MU_OPT_PERMUTE);
  if (MU_OPT_ERR(ret))
    return 1;

  return 0;
}
