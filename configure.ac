# Process this file with autoconf to produce a configure script.
AC_PREREQ([2.69])
AC_INIT([scim-ccinput], [0.3.0], [https://github.com/scim-im/scim-ccinput/issues])
AC_CONFIG_SRCDIR([src/pinyin_parse.c])
AC_CONFIG_HEADERS([config.h])
AC_CONFIG_AUX_DIR([build-aux])
AC_CONFIG_MACRO_DIR([m4])

AM_INIT_AUTOMAKE([foreign])

AM_GNU_GETTEXT_VERSION([0.21])
AM_GNU_GETTEXT([external])

GETTEXT_PACKAGE=scim-ccinput
AC_SUBST(GETTEXT_PACKAGE)
AC_DEFINE_UNQUOTED(GETTEXT_PACKAGE,"$GETTEXT_PACKAGE", [The gettext domain])

LT_INIT([dlopen disable-static])

# Checks for programs.
AC_PROG_CXX
AC_PROG_CC
AC_LANG([C++])

SCIM_VERSION=1.5.0
AC_SUBST(SCIM_VERSION)

PKG_CHECK_MODULES(SCIM, [scim >= $SCIM_VERSION])

# The setup module is a GTK4 plugin for the SCIM setup tool.
PKG_CHECK_MODULES(SCIM_GTKUTILS, [scim-gtkutils >= $SCIM_VERSION],
                  [SCIM_HAS_GTKUTILS=yes], [SCIM_HAS_GTKUTILS=no])
AM_CONDITIONAL(SCIM_BUILD_SETUP, [test "$SCIM_HAS_GTKUTILS" = "yes"])

# libtool option to control which symbols are exported
# right now, symbols starting with _ are not exported
LIBTOOL_EXPORT_OPTIONS='-export-symbols-regex "^[[^_]].*"'
AC_SUBST(LIBTOOL_EXPORT_OPTIONS)

SCIM_ICONDIR=`$PKG_CONFIG --variable=icondir scim`
SCIM_MODULEDIR=`$PKG_CONFIG --variable=moduledir scim`
SCIM_DATADIR=`$PKG_CONFIG --variable=scimdatadir scim`

if test "x$SCIM_ICONDIR" = "x"; then
  SCIM_ICONDIR=${datadir}/scim/icons
fi

if test "x$SCIM_MODULEDIR" = "x"; then
  SCIM_MODULEDIR=${libdir}/scim-1.0
fi

if test "x$SCIM_DATADIR" = "x"; then
  SCIM_DATADIR=${datadir}/scim
fi

AC_SUBST(SCIM_ICONDIR)
AC_SUBST(SCIM_MODULEDIR)
AC_SUBST(SCIM_DATADIR)

AC_CONFIG_FILES([Makefile
                 ccinput.spec
                 configs/ccinput.cfg
                 po/Makefile.in
                 icons/Makefile
                 data/Makefile
                 configs/Makefile
                 src/Makefile
                 scim/Makefile
                 scim/IMEngine/Makefile
                 scim/SetupUI/Makefile])
AC_OUTPUT
