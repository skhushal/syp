#ifndef SYP_CONFIG_H
#define SYP_CONFIG_H

// clang-format off

#ifdef DBG
  #define SYP_BASEDIR "./tmp"
#else
  #define SYP_BASEDIR "./0"
  // TODO:TEST "" instead of "./0"
#endif

#define USRDIR         SYP_BASEDIR "/usr"
#define BINDIR         USRDIR "/bin"
#define LIBDIR         USRDIR "/lib"
#define DATADIR        USRDIR "/share"

#define SYP_DBDIR      SYP_BASEDIR "/var/lib/syp"
#define PKGGRPDIR      SYP_DBDIR "/grp"
#define PKGIDXDIR      SYP_DBDIR "/idx"
#define PKGTRNDIR      SYP_DBDIR "/trn"

#define SYP_CONFDIR    SYP_BASEDIR "/etc/syp"
#define SYP_TMPDIR     SYP_BASEDIR "/var/tmp/syp"
#define SYP_CACHEDIR   SYP_BASEDIR "/var/cache/syp"
#define SYP_LOGDIR     SYP_BASEDIR "/var/log/syp"
#define SYP_RUNDIR     SYP_BASEDIR "/run/syp"



#define SYP_VERSION_MAJOR 0
#define SYP_VERSION_MINOR 1
#define SYP_VERSION_PATCH 0

#define SYP_STRINGIFY_IMPL(x) #x
#define SYP_STRINGIFY(x) SYP_STRINGIFY_IMPL(x)

#define SYP_VERSION \
    SYP_STRINGIFY(SYP_VERSION_MAJOR) "." \
    SYP_STRINGIFY(SYP_VERSION_MINOR) "." \
    SYP_STRINGIFY(SYP_VERSION_PATCH)

#ifndef SYP_BUILD_HASH
  #define SYP_BUILD_HASH "localbuild"
#endif

#ifndef SYP_BUILD_DATE
  #define SYP_BUILD_DATE "nodate"
#endif
// clang-format on

#endif
