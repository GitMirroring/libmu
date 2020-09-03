######################################################################
# Mu (Miscellaneous Utilities) is a general convenience library.     #
# Copyright (C) 2020  Asher Gordon <AsDaGo@posteo.net>               #
#                                                                    #
# This file is part of Mu.                                           #
#                                                                    #
# Mu is free software: you can redistribute it and/or modify it      #
# under the terms of the GNU General Public License as published by  #
# the Free Software Foundation, either version 3 of the License, or  #
# (at your option) any later version.                                #
#                                                                    #
# Mu is distributed in the hope that it will be useful, but WITHOUT  #
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY #
# or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public   #
# License for more details.                                          #
#                                                                    #
# You should have received a copy of the GNU General Public License  #
# along with Mu.  If not, see <https://www.gnu.org/licenses/>.       #
######################################################################

SUBDIRS = programs

AM_VALGRIND_FLAGS = --log-file=valgrind.log --error-exitcode=30	\
		    --leak-check=full --errors-for-leak-kinds=all

AX_GNU_AUTOTEST_INSTALLCHECK_FLAGS =				     \
	LD_LIBRARY_PATH=$(libdir) AUTOTEST_PATH=tests/programs/.libs

# Allow the user to specify AUTOTEST_FLAGS or
# AUTOTEST_INSTALLCHECK_FLAGS.
AX_GNU_AUTOTEST_FLAGS = $(AUTOTEST_FLAGS)
AX_GNU_AUTOTEST_INSTALLCHECK_FLAGS += $(AUTOTEST_INSTALLCHECK_FLAGS)

# Flags to pass to 'make' with VALGRIND set so that the test programs
# will run themselves under Valgrind. Note that VALGRIND is being used
# in two different ways here: the first is the Makefile variable
# $(VALGRIND) in this make instance. That specifies the Valgrind
# executable. The second is the VALGRIND environment variable
# (specified in AUTOTEST_FLAGS). That is so that the test programs
# know to run themselves under Valgrind. The reason that, despite all
# that quoting nonsense, we use AUTOTEST_FLAGS instead of specifying
# VALGRIND directly on the sub-make command line is so that the value
# of VALGRIND will show up in the test logs. It also makes it clearer
# that we are running the tests under valgrind when 'make' prints out
# the 'testsuite' command.
MAKE_VG_FLAGS=AUTOTEST_FLAGS=VALGRIND="'"'$(VALGRIND) $(AM_VALGRIND_FLAGS) $(VALGRIND_FLAGS)'"'"' $(AUTOTEST_FLAGS)'

# Autotest rules.
@AX_GNU_AUTOTEST_RULES_tests@
clean-local: clean-autotest
DISTCLEANFILES = @AX_GNU_AUTOTEST_DCLEAN_tests@
EXTRA_DIST = @AX_GNU_AUTOTEST_DIST_tests@

# Run the test suite without Valgrind.
check-no-valgrind-local: check-autotest
installcheck-no-valgrind-local: installcheck-autotest
if WITH_VALGRIND
# Run the test suite with Valgrind.
check-valgrind-local:
	$(MAKE) $(AM_MAKEFLAGS) $(MAKE_VG_FLAGS) check-no-valgrind
installcheck-valgrind-local:
	$(MAKE) $(AM_MAKEFLAGS) $(MAKE_VG_FLAGS) installcheck-no-valgrind

# Run the test suite both with and without Valgrind. The reason we
# don't just run the test suite with Valgrind is that there could be a
# failure that appears normally, but not when run under Valgrind. Of
# course, it's very unlikely that this would happen and Valgrind
# wouldn't detect any errors, but running the test without Valgrind is
# so cheap compared to running it with Valgrind that the user will
# hardly notice the extra time taken.
#
# We run sub-makes rather than simply depending on the appropriate
# rules, because otherwise two testsuite instances would run at the
# same time in parallel makes. This would mess up the testsuite,
# because they'd both be trying to read and write to the same files at
# the same time.
check-local:
	$(MAKE) $(AM_MAKEFLAGS) check-no-valgrind
	$(MAKE) $(AM_MAKEFLAGS) check-valgrind
installcheck-local:
	$(MAKE) $(AM_MAKEFLAGS) installcheck-no-valgrind
	$(MAKE) $(AM_MAKEFLAGS) installcheck-valgrind
else
check-valgrind-local:
	@echo '====================================================================' 1>&2
	@echo 'Valgrind support is not enabled; reconfigure with --enable-valgrind.' 1>&2
	@echo '====================================================================' 1>&2
	@exit 1
installcheck-valgrind-local: check-valgrind

check-local: check-no-valgrind
installcheck-local: installcheck-no-valgrind
endif
