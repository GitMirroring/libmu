#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

dnl Mu (Miscellaneous Utilities) is a general convenience library.
dnl Copyright (C) 2020  Asher Gordon <AsDaGo@posteo.net>
dnl
dnl This file is part of Mu.
dnl
dnl Mu is free software: you can redistribute it and/or modify it
dnl under the terms of the GNU General Public License as published by
dnl the Free Software Foundation, either version 3 of the License, or
dnl (at your option) any later version.
dnl
dnl Mu is distributed in the hope that it will be useful, but WITHOUT
dnl ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
dnl or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public
dnl License for more details.
dnl
dnl You should have received a copy of the GNU General Public License
dnl along with Mu.  If not, see <https://www.gnu.org/licenses/>.

dnl AC_PREREQ([2.69])
AC_INIT([Mu], [0.0], [AsDaGo@posteo.net])
AC_CONFIG_AUX_DIR([build-aux])
AC_CONFIG_MACRO_DIRS([m4])
AC_CONFIG_SRCDIR([src/compat.c])
AC_CONFIG_HEADERS([config.h])
AC_CONFIG_FILES([Makefile src/Makefile doc/Makefile])
AM_INIT_AUTOMAKE([-Wall -Werror])

# Don't override user variables (CFLAGS, CPPFLAGS, etc.); instead, use
# the AM_* variants.
AC_SUBST([AM_CFLAGS])
AC_SUBST([AM_LDFLAGS])
AC_SUBST([AM_CPPFLAGS])

# The library version information. Note that this is NOT the same as
# the package version. See (libtool) Versioning for more info.
VERSION_INFO=0:0:0
AC_SUBST([VERSION_INFO])

# Set default CFLAGS
: ${CFLAGS=""}

# Checks for programs.
AC_PROG_CC
AC_PROG_CC_STDC
AC_PROG_MKDIR_P
AC_PROG_SED

# Make sure we have at least C99
AS_IF([test "x$ac_cv_prog_cc_c99" = xno],
 [AC_MSG_ERROR([your compiler ($CC) does not support C99])])

# Enable system extensions.
AC_USE_SYSTEM_EXTENSIONS

# These have to go after AC_USE_SYSTEM_EXTENSIONS

# Check for `ar'
AM_PROG_AR
# Initialize Libtool
LT_INIT

# Create rules to generate ChangeLog from git history.
AX_GENERATE_CHANGELOG

# Debugging support (to actually debug Mu, not the program using it)
AC_ARG_ENABLE([debug],
	      [AS_HELP_STRING([--enable-debug@<:@=ARG@:>@],
	      [compile with debugging support (for debugging Mu
	       itself; you probably don't need this); if ARG, pass
	       -gARG to the compiler])],
	      [AS_IF([test "x$enableval" != xno],
	        [AC_DEFINE([DEBUG], [1], [Define if debugging is enabled])

		 AS_IF([test "x$enableval" = xyes],
		  [AX_APPEND_COMPILE_FLAGS([-g -O0], AM_CFLAGS)],
		 dnl else
		  [AX_CHECK_COMPILE_FLAG([-g$enableval],
		   AM_CFLAGS="$AM_CFLAGS -g$enableval"
		   AX_APPEND_COMPILE_FLAGS([-O0], AM_CFLAGS),
		   AX_APPEND_COMPILE_FLAGS([-g -O0], AM_CFLAGS),
		   [-O0])])])],
	      [enable_debug=no])

AS_IF([test "x$enable_debug" = xno],
 [AX_APPEND_COMPILE_FLAGS([-O3], AM_CFLAGS)])

# Debugging assertions
AC_ARG_ENABLE([assert],
	      [AS_HELP_STRING([--disable-assert],
	      [disable assertions])],

	      [AS_IF([test "x$enableval" != xyes && test "x$enableval" != xno],
	       [AC_MSG_ERROR(
		[unsupported argument for --enable-assert: \`$enableval'])])],

	      [enable_assert=yes])

AS_IF([test "x$enable_assert" = xno],
  [AC_DEFINE([NDEBUG], [1], [Define if assertions are disabled])])

# Enable warnings
AC_ARG_ENABLE([Wall],
	      [AS_HELP_STRING([--disable-Wall],
	      [disable warnings enabled by -Wall])],

	      [AS_IF([test "x$enableval" != xyes && test "x$enableval" != xno],
	       [AC_MSG_ERROR(
		[unsupported argument for --enable-Wall: \`$enableval'])])],

	      [enable_Wall=yes])

AS_IF([test "x$enable_Wall" = xyes],
      [AX_CFLAGS_WARN_ALL([AM_CFLAGS])
       AX_APPEND_COMPILE_FLAGS([-Wsuggest-attribute=pure	\
				-Wsuggest-attribute=const	\
				-Wsuggest-attribute=noreturn	\
				-Wsuggest-attribute=format	\
				-Wsuggest-attribute=cold	\
				-Wsuggest-attribute=malloc])])

# Make all warnings fatal
AC_ARG_ENABLE([Werror],
	      [AS_HELP_STRING([--enable-Werror],
	      [Make all warnings fatal])],
	      # Don't put -Werror in AM_CFLAGS yet, because it should
	      # not be set when we check for functions; just make sure
	      # our argument was either "yes" or "no"
	      [AS_IF([test "x$enableval" != xyes -a "x$enableval" != xno],
	       [AC_MSG_ERROR(
		[unsupported argument for --enable-Werror: \`$enableval'])])])

# Checks for libraries.

# Checks for header files.
AC_CHECK_HEADERS([limits.h stdlib.h string.h sys/ioctl.h], [],
		 [AC_MSG_ERROR([required header not found])])

# Checks for typedefs, structures, and compiler characteristics.
AC_TYPE_SIZE_T

# Checks for library functions.
AC_CHECK_FUNCS([memset strchr strdup strerror \
		strncasecmp strtod strtol vsnprintf], [],
	       [AC_MSG_ERROR([required library function not found])])
AC_CHECK_FUNCS([reallocarray strchrnul vasprintf])

# After we've performed all the checks, it should be safe to add
# -Werror to AM_CFLAGS if that was requested
AS_IF([test "x$enable_Werror" = xyes],
      [AX_APPEND_COMPILE_FLAGS([-Werror], [AM_CFLAGS])])

AC_OUTPUT
