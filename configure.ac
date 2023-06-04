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

AC_PREREQ([2.71])
AC_INIT([Mu], [0.0], [libmu-bug@nongnu.org],
	[], [https://nongnu.org/libmu])
AC_CONFIG_AUX_DIR([build-aux])
AC_CONFIG_MACRO_DIRS([m4])
AC_CONFIG_SRCDIR([src/compat.c])
AC_CONFIG_HEADERS([config.h])
AC_CONFIG_FILES([Makefile src/Makefile lib/Makefile
		 tests/Makefile tests/programs/Makefile
		 doc/Makefile doc/examples/Makefile])
AC_CONFIG_FILES([doc/examples/run-example.sh],
		[chmod +x doc/examples/run-example.sh])
AM_INIT_AUTOMAKE([-Wall -Werror])

# Build examples recursively. This provides an 'examples' target that
# we can use to build examples, since they aren't built by
# default. Also provide rules to run the self tests under Valgrind
# only or without Valgrind only.
AM_EXTRA_RECURSIVE_TARGETS([examples check-no-valgrind
			    installcheck-no-valgrind
			    check-valgrind installcheck-valgrind
			    web-manual])

m4_pattern_allow([^AM_V_GEN$])

# Reconfigure when doc/examples/Makefile.am changes. This is because
# we parse doc/examples/Makefile.am when configuring (search for
# "Makefile.am" later in this file).
#
# FIXME: Maybe we should parse doc/examples/Makefile.am at bootstrap
# time and use CONFIGURE_DEPENDENCIES instead.
AC_SUBST([CONFIG_STATUS_DEPENDENCIES],
	 ['$(top_srcdir)/doc/examples/Makefile.am'])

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

# Make sure we have at least C99
AS_IF([test "x$ac_cv_prog_cc_c99" = xno],
 [AC_MSG_ERROR([your compiler ($CC) does not support C99])])

# Enable system extensions. Call this before gl_EARLY because Autoconf
# warns otherwise.
AC_USE_SYSTEM_EXTENSIONS

# This must be invoked right after we ensure that the C compiler is
# working.
gl_EARLY

AC_PROG_MKDIR_P
AC_PROG_SED

# We need Perl to generate src/safe_defs.h. However, most users will
# not need to generate src/safe_defs.h (since it's included in the
# distribution), and therefore will not need Perl.
AM_MISSING_PROG([PERL], [perl])

dnl Don't check for git because AX_GENERATE_CHANGELOG checks for it
dnl anyway. TODO: Maybe we shouldn't depend on this?

# These have to go after AC_USE_SYSTEM_EXTENSIONS

# Check for `ar'
AM_PROG_AR

# Initialize Libtool
LT_INIT

# Create rules to generate ChangeLog from git history.
AX_GENERATE_CHANGELOG

# Create Autotest rules.
dnl Unfortunately, AX_GNU_AUTOTEST does not support the 'TEST-PATH'
dnl parameter of AC_CONFIG_TESTDIR, so we have to use this little hack
dnl to get around that.
dnl
dnl Note: we have to define TMP_AC_CONFIG_TESTDIR to avoid infinite
dnl recursion in the new (push)definition of AC_CONFIG_TESTDIR.
m4_define([TMP_AC_CONFIG_TESTDIR], m4_defn([AC_CONFIG_TESTDIR]))
m4_pushdef([AC_CONFIG_TESTDIR],
 [TMP_AC_CONFIG_TESTDIR([$1], [m4_default([$2], [$1/programs])])])
AX_GNU_AUTOTEST([tests])
m4_popdef([AC_CONFIG_TESTDIR])
m4_undefine([TMP_AC_CONFIG_TESTDIR])

# Generate example rules. We can't simply use implicit rules in the
# Makefile.am, because those are a GNU extension.

# First, parse doc/examples/Makefile.am for the examples.
examples_makefile=$srcdir/doc/examples/Makefile.am
exec 3<"$examples_makefile"
while read line <&3; do
    stop=yes
    for var in EXAMPLES_OUT EXAMPLES_NOOUT; do
	eval value=\$$var
	AS_IF([test "x$value" = x],
	 [value=`AS_ECHO(["$line"]) | $SED "s/^$var[ \t]*=[ \t]*//"`
	  AS_IF([test "x$value" != "x$line"],
	   [eval "$var=\$value"],
	   [stop=no])],
	 [continue])
    done
    AS_IF([test "x$stop" = xyes], [break])
done
exec 3<&-

AS_IF([test "x$EXAMPLES_OUT" = x] || [test "x$EXAMPLES_NOOUT" = x],
 [AC_MSG_ERROR([cannot parse $examples_makefile])])

for example in $EXAMPLES_OUT; do
    # We depend on the *.c files and run-example.sh.in, because we
    # wan't to avoid rebuilding these if we don't need to. Since
    # run-example.sh is produced by configure, if we depended on that,
    # we would rebuild these every time we are configured, which is
    # not what we want. So depend on run-example.sh.in instead.
    EXAMPLE_RULES_DOC="$EXAMPLE_RULES_DOC
examples/$example.output.texi: examples/$example.run "\
"examples/$example.c examples/run-example.sh.in
"'	cd examples && $(MAKE) $(AM_MAKEFLAGS) '$example.output.texi

    EXAMPLE_RULES_EXAMPLES="$EXAMPLE_RULES_EXAMPLES
$example.output.texi: $example.run $example "\
'run-example.sh
	$(AM_V_GEN)$(SHELL) run-example.sh '"$example.run $example.output.texi"
done

AC_SUBST([EXAMPLE_RULES_DOC])
AC_SUBST([EXAMPLE_RULES_EXAMPLES])
AM_SUBST_NOTMAKE([EXAMPLE_RULES_DOC])
AM_SUBST_NOTMAKE([EXAMPLE_RULES_EXAMPLES])

# Generate the example variables.
for example in $EXAMPLES_OUT $EXAMPLES_NOOUT; do
    EXAMPLE_TEXIS="$EXAMPLE_TEXIS $example.c.texi"
    EXAMPLE_CS="$EXAMPLE_CS $example.c"
done
for example in $EXAMPLES_OUT; do
    EXAMPLE_TEXIS="$EXAMPLE_TEXIS $example.output.texi"
    EXAMPLE_RUNS="$EXAMPLE_RUNS $example.run"
done
AC_SUBST([EXAMPLE_TEXIS])
AC_SUBST([EXAMPLE_CS])
AC_SUBST([EXAMPLE_RUNS])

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
	      [disable most warnings])],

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
				-Wsuggest-attribute=malloc	\
				-Wswitch-enum],
			       [AM_CFLAGS])])

# Make all warnings fatal
AC_ARG_ENABLE([Werror],
	      [AS_HELP_STRING([--enable-Werror],
	      [make all warnings fatal])],
	      # Don't put -Werror in AM_CFLAGS yet, because it should
	      # not be set when we check for functions; just make sure
	      # our argument was either "yes" or "no"
	      [AS_IF([test "x$enableval" != xyes -a "x$enableval" != xno],
	       [AC_MSG_ERROR(
		[unsupported argument for --enable-Werror: \`$enableval'])])])

# Support for running self tests under Valgrind. Both Gnulib and the
# Autoconf Archive have macros for this, but neither are quite
# flexible enough.
AC_ARG_WITH([valgrind],
	    [AS_HELP_STRING([--without-valgrind@<:@=VALGRIND@:>@],
	    [disable running self tests under Valgrind (default is to
	     use Valgrind if available); if VALGRIND is given, it will
	     be used instead of 'valgrind'])])

AS_IF([test "x$with_valgrind" != xno],
 [AS_IF([test "x$with_valgrind" = xyes || \
	 test "x${with_valgrind+set}" != xset],
   [valgrind=valgrind],
   [valgrind=$with_valgrind])
  AC_CHECK_PROGS([VALGRIND], [$valgrind])
  AS_IF([test "x${VALGRIND+set}" != xset],
   [AS_IF([test "x${with_valgrind+set}" = xset],
     [AC_MSG_ERROR([cannot find $valgrind])],
     [with_valgrind=no])])])

AM_CONDITIONAL([WITH_VALGRIND], [test "x$with_valgrind" != xno])

# Initialize Gnulib
gl_INIT

# Checks for libraries.

# Checks for header files.
AC_CHECK_HEADERS([limits.h stdint.h stdlib.h \
		  string.h sys/ioctl.h unistd.h], [],
		 [AC_MSG_ERROR([required header not found])])
AC_CHECK_HEADERS([fcntl.h])

# Checks for typedefs, structures, and compiler characteristics.
AC_TYPE_PID_T
AC_TYPE_SIZE_T
AC_TYPE_SSIZE_T
AC_TYPE_UINT16_T

# Checks for library functions.
AC_FUNC_FORK
AC_CHECK_FUNCS([clock_gettime memset strcasecmp strchr strdup	\
		strerror strncasecmp strndup strtod strtol	\
		vsnprintf], [],
	       [AC_MSG_ERROR([required library function not found])])
AC_CHECK_FUNCS([dup2 reallocarray setenv strchrnul \
		strtoul strtoull vasprintf])

# After we've performed all the checks, it should be safe to add
# -Werror to AM_CFLAGS if that was requested
AS_IF([test "x$enable_Werror" = xyes],
      [AX_APPEND_COMPILE_FLAGS([-Werror], [AM_CFLAGS])])

AC_OUTPUT
