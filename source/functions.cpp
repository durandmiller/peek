#include <MenuItem.h>
#include <Message.h>
#include "Setup.h"
#include "constants.h"

// menu helpers -----------------------------------------------------------

BMenuItem* menuMaker(char* label, BMessage* send,char trigger, bool marked) {
  BMenuItem *bob = new BMenuItem( label, send, trigger );
  bob->SetMarked(marked);
  return bob;
}

BMenuItem* slideshowHelper( char* label, int32 delay, Setup* setup ) {
      BMessage *msg = new BMessage(PEEK_SLIDESHOW_DELAY);
      msg->AddInt32("delay",delay);
      BMenuItem *temp = new BMenuItem(label,msg   );
      if (setup->SlideshowDelay() == (unsigned long)(delay * 1000000) ) temp->SetMarked(true);  
     return temp;
}

BMenuItem* mouseHelper( char* label, int32 button, int32 opp, Setup* setup ) {
      BMessage *msg = new BMessage( PEEK_MOUSE_CHANGE );  
      msg->AddInt32("button",button);  
      msg->AddInt32("action",opp);
      BMenuItem *temp = new BMenuItem(label,msg );

      if (button == 0) if (setup->LeftMouseAction() == opp)   temp->SetMarked(true);
      if (button == 1) if (setup->MiddleMouseAction() == opp) temp->SetMarked(true);
      if (button == 2) if (setup->RightMouseAction() == opp)  temp->SetMarked(true);

      return temp;
}

BMenuItem* thumbHelper( char* label, int32 size, Setup *setup) {
       BMessage *msg = new BMessage(PEEK_THUMB_CHANGE); 
       msg->AddInt32("size",size);
       BMenuItem *temp = new BMenuItem( label , msg );
       if (setup->ThumbSize() == size) temp->SetMarked(true);
       return temp;
}

// ---------------- end menu helpers

// ---------------------- PLUG IN CONTROLS ------------------------------------
//

#include <image.h>
#include <Menu.h>
#include <Directory.h>
#include <File.h>
#include <Path.h>
#include "constants.h"
#include <String.h>
#include <Entry.h>

BMenu* PluginMenu(BString *path, BString *n, int32 what) {
      BMenu* result = new BMenu(n->String());
      BDirectory *dir = new BDirectory( path->String() );

      BPath thePath;

      long int (*identify)(BString*, BString*);

      if (dir->InitCheck() == B_OK) {
           dir->Rewind();
           BEntry entry;
           while ( (dir->GetNextEntry( &entry, true )) == B_OK) {
            if (entry.IsDirectory() == false) {
              entry.GetPath( &thePath );
               
              image_id addon;
              addon = load_add_on( thePath.Path() );
              
              if (addon >= 0) {              
                 if ( (get_image_symbol( addon, "identify" , B_SYMBOL_TYPE_TEXT, (void**)&identify )) == B_OK) {
                       BString *name = new BString();
                       BString *category = new BString();
                       (*identify)(name, category);

                          BMessage *msg = new BMessage( what );
                          msg->AddString("file", thePath.Path());
                          result -> AddItem( new BMenuItem( name->String(), msg ) );

                       delete name;
                       delete category;

                 }
                 unload_add_on( addon );
               }
            }
          } 
      }

      delete dir;
      return result;
}


void RunFilePlugin(BString *path, BList *n, char *f) {
      long int (*init)(int32,BString*, BList*);

      image_id addon;
      addon = load_add_on( f );
   
      get_image_symbol( addon, "init" , B_SYMBOL_TYPE_TEXT, (void**)&init );
      (*init)(addon,path, n);
}

void KillPlugin(int32 i) {
      bool (*clean)();
      get_image_symbol( i, "clean" , B_SYMBOL_TYPE_TEXT, (void**)&clean );
   
      do {
      } while ( (*clean)() == false );
      unload_add_on( i );
}

