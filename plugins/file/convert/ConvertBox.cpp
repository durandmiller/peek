#include "ConvertBox.h"

#include <String.h>
#include <Directory.h>
#include <Entry.h>
#include <TranslatorRoster.h>
#include <File.h>
#include <TranslationUtils.h>
#include <BitmapStream.h>
#include <Bitmap.h>
#include <Directory.h>
#include <NodeInfo.h>
#include <Alert.h>
#include <stdio.h>
#include <Application.h>
#include <MenuField.h>
#include <MenuItem.h>



ConvertBox::ConvertBox(int32 i, BRect r, BString *p, BList *re)
: BWindow( r, "convertBox", B_FLOATING_WINDOW, B_NOT_RESIZABLE, B_WILL_DRAW )
 {
  info = NULL;
  path = p;
  refs = re;
  myID = i;
  BView *main = new BView(Bounds(),"main", B_FOLLOW_ALL_SIDES, B_WILL_DRAW);
  
  main->SetViewColor( ui_color(B_MENU_BACKGROUND_COLOR) );
  BStringView *label = new BStringView( BRect(10,10,290,50), "label", 
                                          "Folder Convert v0.5"
                                      );

  main->AddChild(label);                                 


  if ( re == NULL) {
       BString *hey = new BString("Working on: ");
       *hey<<p->String();
       BStringView *where = new BStringView( BRect(10,60,290,100), "target", hey->String() );
       delete hey;
       main->AddChild(where);
  } else {
       BString *hey = new BString("Working on a bunch of files.");
       BStringView *where = new BStringView( BRect(10,60,290,100), "target", hey->String() );
       delete hey;
       main->AddChild(where);
  }
  
  removeExt = new BCheckBox(BRect(20,150,260,170), "remove","Remove old file extension", NULL );
  appendExt = new BCheckBox(BRect(20,175,260,195), "append","Append new file extension", NULL );

  main->AddChild(removeExt);
  main->AddChild(appendExt);

  okButton = new BButton( BRect(210, 320, 260, 340), "okbutton", "OK", new BMessage( OKBUTTON ) );
  cancelButton = new BButton( BRect(270, 320, 340, 340), "cancelbutton", "Cancel", new BMessage( CANCELBUTTON ) );

  main->AddChild( okButton );
  main->AddChild( cancelButton );


  yes = new BMenu("format types");
  yes->SetLabelFromMarked(true);
  
          translator_id *list;
          int32 num;
          BTranslatorRoster::Default()->GetAllTranslators(&list,&num);
 
            for (int i=0; i < num; i++) {
               int32 numOfTypes;
               const translation_format *in_types,*out_types;            // WE'RE LOOKING FOR ALL TYPES THAT ACCEPT BBITMAPS AS INPUT
               BTranslatorRoster::Default()->GetInputFormats(list[i],&in_types,&numOfTypes);
               
               for (int j = 0; j <numOfTypes; j++) {
                      if (in_types[j].type == B_TRANSLATOR_BITMAP) {
                         BTranslatorRoster::Default()->GetOutputFormats(list[i],&out_types,&numOfTypes);
                         for (int po = 0; po < numOfTypes; po ++) 
                           if (out_types[po].type != B_TRANSLATOR_BITMAP) {
                               BMessage *msg = new BMessage( 'heya' );

                               msg->AddInt32("translator_id",list[i]);
                               msg->AddInt32("type_const",out_types[po].type);
                               msg->AddString("type_name",out_types[po].name);
                               msg->AddString("mime_type",out_types[po].MIME);
                              
                               yes->AddItem(  new BMenuItem(out_types[po].name, msg ) );
                           }   
                      }
                }
            }
  
  
  BMenuField *heyhey = new BMenuField( BRect(30, 110,220,150), "choice", "Convert to:", yes );
  
  main->AddChild(heyhey);



  AddChild(main);
}


void ConvertBox::MessageReceived( BMessage *e) {
     switch (e->what) {
        case 'heya':      
                          if (info != NULL) delete info;
                          info = new BMessage(*e);
                          break;
        case OKBUTTON: Action(); 
        case CANCELBUTTON: {
                            Hide();
                            BMessage *msg = new BMessage( DEATH );
                            msg->AddInt32("image_id",myID);
                            be_app->PostMessage( msg );
                            delete msg;
                            break;
                           }
        default:  BWindow::MessageReceived(e);
     }
}


void ConvertBox::Quit() {
     if (path != NULL) delete path;
     
     if (refs != NULL) {
      entry_ref *toDel = NULL;
      while ( (toDel = (entry_ref*) refs->RemoveItem((int32)0)) != NULL) {
         delete toDel;
      }
      refs->MakeEmpty();
      delete refs;
     }
     
     BWindow::Quit();
}


void ConvertBox::Action() {
      Hide();
      BWindow *yebo = new BWindow( BRect(10,30,300,80), "yebo", B_FLOATING_WINDOW, B_WILL_DRAW );
      
//      yebo->SetColor(  ui_color(B_MENU_BACKGROUND_COLOR) ); 

      
      BStatusBar *progress = new BStatusBar( BRect(5,2,285, 22), "progress" );
      yebo->AddChild(progress);
      BStringView *name = new BStringView( BRect( 5, 30, 290, 45) ,"name", "beginning...");
      yebo->AddChild( name );
       
      if ((new BAlert("bob","Are you sure?","OK","Cancel"))->Go() == 0) {
         yebo->Show();       
     
         BTranslatorRoster *roster = BTranslatorRoster::Default();
         uint32 desired_format_constant = info->FindInt32("type_const");

         refs = RefList();
         
         int32 top = refs->CountItems();
         
         progress->SetMaxValue(top);
         
         for (int32 i = 0; i < top; i++) {
            yebo->Lock();
            entry_ref *theref = (entry_ref*) refs->ItemAt(i);
             // update the name
               entry_ref *sam = new entry_ref(*theref);
            BEntry *entry = new BEntry(sam);
               char fileName[B_FILE_NAME_LENGTH];
               entry->GetName(fileName);
               name->SetText(fileName);
            progress->Update(1);   // update the status bar
            yebo->Unlock();
            Sync();


            if (IsType(entry,"image")) 
              if (IsType(entry, (char*)info->FindString("mime_type") ) == false) {
               
               BString *newName = GetFileName( entry );
               entry->Rename("PEEKIBOO102",true);
               
               BFile *inFile = new BFile( entry, B_READ_ONLY );
               BBitmap *thePic = BTranslationUtils::GetBitmap( inFile );
               BBitmapStream *strm = new BBitmapStream(thePic);
 
               BString *newPath = new BString(path->String());
               *newPath<<"/"<<newName->String();
 
               BFile *outFile = new BFile(newPath->String() , B_WRITE_ONLY | B_CREATE_FILE | B_ERASE_FILE);
               delete newPath;
 
               roster->Translate(strm,  NULL, NULL, outFile, desired_format_constant );
 
               BNodeInfo *ni = new BNodeInfo(outFile);
               ni->SetType( info->FindString("mime_type") );
               delete ni;
 
 
               delete outFile;
               delete inFile;
 
               strm->DetachBitmap( &thePic );
               delete thePic;
               delete strm;
               
               delete newName;
               
              }


            delete sam;
            delete entry;
         }

      }

      yebo->Lock();
      yebo->Quit();
      
}



/*
// Action -- will parse through the directory, translating everything...
void ConvertBox::Action() {

  if ((new BAlert("bob","Are you sure?","OK","Cancel"))->Go() == 0) {

    BStatusBar* progress = new BStatusBar( Bounds(), "status" );
    Add( progress );


    BTranslatorRoster *roster = BTranslatorRoster::Default();
    uint32 desired_format_constant = info->FindInt32("type_const");
    
    char targetDir[B_PATH_NAME_LENGTH];
    setup->CurrentPath( targetDir );
 
    BString dir = targetDir;
    dir += "/";
 
    BDirectory *list = new BDirectory( dir.String() );
    progress->SetMaxValue( list->CountEntries() );

    list->Rewind();

    BEntry *entry = new BEntry();
    
    
     while (list->GetNextEntry(entry, true) == B_OK) {
        progress->Update( 1 );
        Sync();
        if (((WindowPeek*)motherWindow)->IsType(entry,"image")) 
          if (((WindowPeek*)motherWindow)->IsType(entry, (char*)info->FindString("mime_type") ) == false) {

              BString *newName = GetFileName( entry );
              entry->Rename("PEEKIBOO102",true);
              
              BFile *inFile = new BFile( entry, B_READ_ONLY );
              BBitmap *thePic = BTranslationUtils::GetBitmap( inFile );
              BBitmapStream *strm = new BBitmapStream(thePic);

              BFile *outFile = new BFile(list, newName->String() , B_WRITE_ONLY | B_CREATE_FILE | B_ERASE_FILE);

              roster->Translate(strm,  NULL, NULL, outFile, desired_format_constant );

              BNodeInfo *ni = new BNodeInfo(outFile);
              ni->SetType( info->FindString("mime_type") );
              delete ni;


              delete outFile;
              delete inFile;

              strm->DetachBitmap( &thePic );
              delete thePic;
              delete strm;
              
              delete newName;
        }
     }

    delete entry;
    delete list;
  }
}

*/

BString* ConvertBox::GetFileName( BEntry * e) {
    char fileName[B_FILE_NAME_LENGTH];
    e->GetName( fileName );
    BString *playing =  new BString( fileName );

    if (removeExt->Value() == B_CONTROL_ON) {
       int32 fo = playing->FindLast('.'); 
       *playing = playing->Remove(  fo,  playing->CountChars() - fo );
    }
    
    if (appendExt->Value() == B_CONTROL_ON) {
         BString *t = new BString();
         *t<< info->FindString("type_name");
         t->ToLower();
         t->RemoveAll(" image");
         *playing<<"."<<*t;
         delete t;
    }
    
    return playing;
}

BList *ConvertBox::RefList() {
  if (refs != NULL) return refs;

  refs = new BList();
  BDirectory *dir = new BDirectory( path->String() );

   if (dir->InitCheck() == B_OK) {
        dir->Rewind();
        entry_ref *toAdd = new entry_ref;
        while (dir->GetNextRef( toAdd ) == B_OK) {
           refs->AddItem(  (void*)toAdd );
           toAdd = new entry_ref;
        }
   }


  delete dir;
  return refs;
}


bool ConvertBox::IsType(BEntry *file, char* str) {
       bool answer = false;
       BNode *myNode = new BNode(file);
       BNodeInfo *myNodeInfo = new BNodeInfo(myNode);
       
       char typem[B_MIME_TYPE_LENGTH];
       myNodeInfo->GetType(typem);

       BMimeType *total = new BMimeType(typem);
       BMimeType *superdude = new BMimeType();
       
       if (total->GetSupertype(superdude) == B_OK)
          if (strcmp(str,superdude->Type())==0) answer = true;
       
       delete superdude;
       delete total;
       delete myNodeInfo;
       delete myNode;
       return answer;  
}

