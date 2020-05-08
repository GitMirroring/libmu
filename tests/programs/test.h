/********************************************************************\
 * Mu (Miscellaneous Utilities) is a general convenience library.   *
 * Copyright (C) 2020  Asher Gordon <AsDaGo@posteo.net>             *
 *                                                                  *
 * This file is part of Mu.                                         *
 *                                                                  *
 * Mu is free software: you can redistribute it and/or modify it    *
 * under the terms of the GNU General Public License as published   *
 * by the Free Software Foundation, either version 3 of the         *
 * License, or (at your option) any later version.                  *
 *                                                                  *
 * Mu is distributed in the hope that it will be useful, but        *
 * WITHOUT ANY WARRANTY; without even the implied warranty of       *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the    *
 * GNU General Public License for more details.                     *
 *                                                                  *
 * You should have received a copy of the GNU General Public        *
 * License along with Mu.  If not, see                              *
 * <https://www.gnu.org/licenses/>.                                 *
\********************************************************************/

/*
 * test.h -- common header to be included by all test programs
 */

#ifndef _TEST_H
#define _TEST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/* Mu includes */
#include <options.h>
#include <format.h>

/* This must be the last "option" to appear in the option list. */
#define TEST_HELP_END						\
  _test_name_opt, _test_version_opt, { 0 }, { 0 }, { 0 }, { 0 }

#define _TEST_DESC_START				\
  "Test " TEST_SUBJECT ". This program is part of the "	\
  PACKAGE_STRING " test suite."

#ifdef TEST_DESC
# define _TEST_FULL_DESC _TEST_DESC_START "\n\n" TEST_DESC
#else
# define _TEST_FULL_DESC _TEST_DESC_START
#endif

/* A convenience macro to create a help option. */
#define test_create_help_option(options, usage)			\
  mu_create_help_option(options, argv[0], usage, "test "	\
			TEST_SUBJECT, _TEST_FULL_DESC,		\
			"Report bugs and test failures to "	\
			PACKAGE_BUGREPORT ".", "1", NULL,	\
			PACKAGE_STRING " Test Suite",		\
			NULL, MU_HELP_ALL)

/*
 * Print version information and exit.
 */
static int _test_print_version(void *data, char *err) {
  unsigned short col = 0;
  if (mu_format(stdout, 0, 70, &col, 0, 0,
TEST_NAME ": part of the " PACKAGE_STRING " test suite.\n\
Copyright (C) 2020 Asher Gordon <AsDaGo@posteo.net>\n\
\n\
This test suite is part of " PACKAGE_NAME ".\n\
\n"
PACKAGE_NAME " comes with ABSOLUTELY NO WARRANTY. You can \
redistribute and/or modify " PACKAGE_NAME " under the terms of the \
GNU General Public License, version 3 or, at your option, any later \
version.\n\
\n\
For more information, see the file COPYING.\n") < 0 ||
      fflush(stdout) == EOF) {
    snprintf(err, MU_OPT_ERR_MAX,
	     "cannot print version information: %s", strerror(errno));
    return 1;
  }
  exit(0);
}

/*
 * Print the name of the program (passed in `data') and exit.
 */
static int _test_print_name(void *data, char *err) {
  const char *name = data;
  if (puts(name) == EOF) {
    snprintf(err, MU_OPT_ERR_MAX,
	     "cannot print program name, '%s': %s",
	     name, strerror(errno));
    return 1;
  }
  exit(0);
}

/*
 * An option to print version information. This is used by
 * ../testsuite.
 */
const MU_OPT _test_version_opt = {
  .short_opt	= 'v',
  .long_opt	= "version",
  .has_arg	= MU_OPT_NONE,
  .callback_none = _test_print_version,
  .help		= "print version information and exit"
};

/*
 * An option to print out the name of the program (argv[0]). We have
 * to #define it so we can use 'argv[0]'.
 */
#define _test_name_opt {					\
    .long_opt	= "name",					\
    .has_arg	= MU_OPT_NONE,					\
    .callback_none = _test_print_name,				\
    .cb_data	= argv[0],					\
    .help	= "print the name of this program and exit"	\
  }

#endif /* !_TEST_H */
