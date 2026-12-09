#ifndef LIBRARY_MENU_H
#define LIBRARY_MENU_H

#include "library.h"

// Giao diện console: menu chính và các menu con.
void runMenu(Library& lib);
// Nạp dữ liệu mẫu từ data/*_sample.txt.
void importSampleData(Library& lib);

#endif
