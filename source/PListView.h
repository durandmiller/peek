#ifndef _P_LIST_VIEW_H
#define _P_LIST_VIEW_H

#include <ListView.h>
#include <Entry.h>
#include "PListItem.h"

class PListView : public BListView {
  public:
   PListView(BRect, char*, list_view_type, uint32, uint32);
   int32 IndexOf(entry_ref);
   void MessageReceived(BMessage *);
};

#endif