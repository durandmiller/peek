#include "PeekApp.h"
#include <string.h>
#include <Roster.h>
#include <StorageKit.h>
#include <Alert.h>
#include <List.h>
#include <image.h>

extern void KillPlugin(int32 i);


PeekApp::PeekApp() : BApplication("application/x-vnd.Peek") {
  // set up the Setup object
  setup = new Setup();
  if (LoadSetup()) SetDefaults();
  setup->SetFullScreen( false );  // just incase the last person left in full screen mode.
  setup->SetCompactMode( false ); // just in case too..
  setup->SetSliding(false);       // and again.
  setup->SetThumbnailMode(false); // <------------------ THIS SHOULD BE FIXED


                                  // If the user doesn't want the old directory, fix it for her.
  if (setup->RememberPath() == false) {
       BPath homePath;
       if (find_directory(B_USER_DIRECTORY,&homePath) == B_OK) setup->SetCurrentPath( homePath.Path() );
  }

  app_info appInfo;
  be_app->GetAppInfo(&appInfo);

  BPath *tempPath = new BPath(&appInfo.ref);
  tempPath->GetParent(tempPath);
  char runningPath[B_PATH_NAME_LENGTH];
  strcpy(runningPath,tempPath->Path());
  delete tempPath;
  setup->SetRunningPath(runningPath);
  // setup is now updated with info


  // load language
  words = new Language();
  LoadLanguage();

  compactMode = false;
  mainWindow = new WindowPeek( setup->WindowFrame(), "Peek", setup, words);
}



void PeekApp::LoadLanguage() {
  char fileName[B_FILE_NAME_LENGTH];
  char temp[B_FILE_NAME_LENGTH];
  setup->DefaultLanguage(temp);
  setup->RunningPath(fileName);
  strcat(fileName,"/languages/");
  strcat(fileName,temp);
  if (words->Load(fileName) != B_OK) {
    (new BAlert("no default","Default language file not found (or corrupt)! trying for english.","pour for vour?"))->Go();
     setup->RunningPath(fileName);
     strcat(fileName,"/languages/english");
      if (words->Load(fileName) != B_OK) {
        (new BAlert("no language","English not found  (or corrupt). Your Peek needs the file languages/english to run. Try renaming one of the other language files to 'english' or download a full copy of Peek. ","no!"))->Go(); 
        be_app->PostMessage(B_QUIT_REQUESTED);
      }
   }  
}


void PeekApp::Quit() {
  if (compactMode == false) SaveSetup();
  BApplication::Quit();
}

void PeekApp::ReadyToRun() {
   mainWindow->Show();
}

void PeekApp::RefsReceived(BMessage* e) {
  entry_ref file;
  entry_ref *toAdd;;

  int32 counter = 0;
  compactMode = true;
  BList *newList = new BList();
  if (e->FindRef("refs",counter++,&file) == B_OK) {
       BEntry *dada = new BEntry( &file, true );
       if ( mainWindow->IsType(dada, "image") ) {
             toAdd = new entry_ref;
             *toAdd = file;
             newList->AddItem(  (void*) toAdd );
       }
       delete dada;
  }

  if (IsLaunching()) {
         mainWindow->SetCompactMode( true );
         setup->SetViewingMode( PEEK_IMAGE_WINDOW_TO_IMAGE );
         setup->SetLoadIntoCenter(true);
  }   

  mainWindow->LoadImages( newList );

  if (IsLaunching()) mainWindow->CenterWindow();
  delete newList;
}

void PeekApp::MessageReceived(BMessage* e) {
  switch (e->what) {
    case DEATH:  {
                    int32 image = e->FindInt32("image_id");
                    KillPlugin(image);
                    break;
                 }
    
    case PEEK_SAVE_FILE:	{ mainWindow->PostMessage(e); 
                               break;
                             }
    case PEEK_LANGUAGE_CHANGE:  {
                                  mainWindow->Quit();
                                  char lang[B_FILE_NAME_LENGTH];
                                  strcpy(lang, e->FindString("filename"));
                                  setup->SetDefaultLanguage(lang);
                                  LoadLanguage();
                                  mainWindow = new WindowPeek( setup->WindowFrame(), "Peek", setup, words);
                                  mainWindow->Show();
                                  break;
                                }
    case PEEK_DOCUMENTATION:    ShowHTML();  break;
    case B_NODE_MONITOR:        mainWindow->PostMessage(B_NODE_MONITOR); break;
    default: BApplication::MessageReceived(e); break;
  }
}

void PeekApp::AboutRequested() {
 char aboutMsg[255];
 strcpy(aboutMsg,PeekVersion);
 strcat(aboutMsg, words->Return(L_BALERT_ABOUT));
 (new BAlert("AboutBox",aboutMsg, words->Return(L_OK) ))->Go();
}

void PeekApp::ShowHTML() {
  char fileName[B_PATH_NAME_LENGTH];
  setup->RunningPath(fileName);
  strcat(fileName,"/html/index.html");

  BEntry *htmlFile = new BEntry(fileName);
  if (htmlFile->InitCheck() != B_OK) {
    delete htmlFile;
    return;
  }  
  entry_ref htmlRef;
  htmlFile->GetRef(&htmlRef);
  
  status_t success = be_roster->Launch(&htmlRef);
  if ( success != B_OK && success != B_ALREADY_RUNNING ) 
    (new BAlert("missingAlert", words->Return(L_BALERT_MISSING_HTML), words->Return(L_OK)))->Go();

  delete htmlFile;
}

BMessage* PeekApp::SetupNegotiationMessage(int32 action) {
  // setting up our negotiation message for any other applications.
  BMessage *msg = new BMessage(B_SIMPLE_DATA);
  // see ***************************************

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
                   // **************************************************************
                   // Set up the external negotiation message
                   msg->AddString("be:types",out_types[po].MIME);
                   msg->AddString("be:filetypes",out_types[po].MIME);
                   msg->AddString("be:type_descriptions",out_types[po].name); 
                 }   
              break;
          }
         }
      }


    msg->AddString("be:types",B_FILE_MIME_TYPE);

    if (action == 0) {
       msg->AddInt32("be:actions",B_COPY_TARGET);
       msg->AddInt32("be:actions",B_MOVE_TARGET);
       msg->AddInt32("be:actions",B_TRASH_TARGET);
    } else {
       msg->AddInt32("be:actions",action);
    }


    msg->AddString("be:clip_name","Peek clipping");
    // **************** negotiation message set up now. 
    return msg;
}

void PeekApp::SetDefaults() {
   setup->SetVersion(PeekVersion);
   setup->SetDefaultLanguage("english");
   setup->SetWindowFrame(BRect(10,50,610,450));   //  (0,0) -> (600,400) => each (200,400)
   setup->SetFileListRight( 200 );
   setup->SetViewingMode(PEEK_IMAGE_NORMAL);
   setup->SetFollowFile(true);
   setup->SetImagesOnly(false);
   setup->SetThumbSize(128);
   setup->SetLoadIntoCenter(true);
   setup->SetRunNonImageFiles(true);
   setup->SetFullScreen(false);
   setup->SetSliding(false);
   setup->SetSlideshowDelay(4000000);
   setup->SetSlideshowMode(PEEK_SLIDESHOW_DESCENDING);
   
   setup->SetRightMouseAction(P_DRAGGING);
   setup->SetMiddleMouseAction(P_HIDEFILES);
   setup->SetLeftMouseAction(P_SCROLLING);
   setup->SetWheelMouseAction(P_WHEEL_SCROLL_LIST);
   
   setup->SetDragAction(0);
   setup->SetCompactMode(false);
   setup->SetDragMode(true);
   setup->SetRememberPath(false);

   BMessage *msg = SetupNegotiationMessage(0);
   setup->SetNegotiationMessage(msg);
}

void PeekApp::SaveSetup() {

 BPath *settingsPath = new BPath();

 if (find_directory(B_USER_SETTINGS_DIRECTORY,settingsPath) == B_OK) {
   BDirectory *settingsDirectory = new BDirectory(settingsPath->Path());
   BEntry  *settingsEntry = new BEntry();

   if ( settingsDirectory->FindEntry("Peek_settings",settingsEntry) == B_NO_ERROR){
      BFile *settingsFile = new BFile(settingsEntry,B_WRITE_ONLY);
      settingsFile->Write(setup,sizeof(Setup));
      delete settingsFile;
   } else {
      BFile *settingsFile = new BFile(); 
      settingsDirectory->CreateFile("Peek_settings",settingsFile);
      settingsFile->Write(setup,sizeof(Setup));
      delete settingsFile;
   };
    
   delete settingsEntry;
   delete settingsDirectory;
 }

 delete settingsPath;
}

bool PeekApp::LoadSetup() {
 BPath *settingsPath = new BPath();
 bool fail = false;

 if (find_directory(B_USER_SETTINGS_DIRECTORY,settingsPath) == B_OK) {
   BDirectory *settingsDirectory = new BDirectory(settingsPath->Path());
   BEntry *settingsEntry = new BEntry();

   if ( settingsDirectory->FindEntry("Peek_settings",settingsEntry) == B_NO_ERROR){
      BFile *settingsFile = new BFile(settingsEntry,B_READ_ONLY);
      settingsFile->Read(setup,sizeof(Setup));
      delete settingsFile;

      char ver[10];
      setup->Version(ver);

      if (strcmp(ver,PeekVersion)!=0) fail = true;
   }  else fail = true;
    
   delete settingsEntry;
   delete settingsDirectory;
 } else fail = true;

 delete settingsPath;
 return fail;
}
