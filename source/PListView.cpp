//    Peek, An Image Viewing Program for BeOS
//    Copyright (C) 2000 Durand Miller
//
//    This program is free software; you can redistribute it and/or modify
//    it under the terms of the GNU General Public License as published by
//    the Free Software Foundation, version 2.
//
//    This program is distributed in the hope that it will be useful,
//    but WITHOUT ANY WARRANTY; without even the implied warranty of
//    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//    GNU General Public License for more details.
//
//    You should have received a copy of the GNU General Public License
//    along with this program; if not, write to the Free Software
//    Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
//

#include "PListView.h"


PListView::PListView(BRect R, char* name, list_view_type a, uint32 b, uint32 c) 
: BListView(R,name,a,b,c)
{
}

int32 PListView::IndexOf(entry_ref cmp) {
  int32 pos ;
  entry_ref tmp;
  for (pos = 0; pos < CountItems(); pos ++) {
    ((PListItem*)ItemAt(pos))->GetRef(&tmp);
    if ( strcmp(tmp.name,cmp.name) == 0) break;
  }
  
  return pos;
}

#include "PeekWindow.h"

void PListView::MessageReceived(BMessage *e) {
   switch (e->what) {
     case B_MOUSE_WHEEL_CHANGED: ((PeekWindow*)Window())->HandleMouseWheel(e); break;
     default:  BListView::MessageReceived(e); break;
   }
}      