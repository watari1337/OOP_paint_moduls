#ifndef HOUSE_GLOBAL_H
#define HOUSE_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(HOUSE_LIBRARY)
#define HOUSE_EXPORT Q_DECL_EXPORT
#else
#define HOUSE_EXPORT Q_DECL_IMPORT
#endif

#endif // HOUSE_GLOBAL_H
