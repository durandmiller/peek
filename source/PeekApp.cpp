#include "PeekApp.h"
#include <string.h>
#include <Roster.h>
#include <StorageKit.h>
#include <Alert.h>

PeekApp::PeekApp() : BApplication("application/x-vnd.Peek") {
  // set up the Setup object
  setup = new Setup();
  if (LoadSetup()) SetDefaults();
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
//  SaveSetup();
  BApplication::Quit();
}

void PeekApp::ReadyToRun() {
   mainWindow->Show();
}

void PeekApp::RefsReceived(BMessage* e) {
  entry_ref file;
  int32 counter = 0;
  if (e->FindRef("refs",counter++,&file) == B_OK) {
       BEntry *eFile = new BEntry(&file);
       if (IsLaunching()) setup->SetViewingMode(PEEK_IMAGE_WINDOW_TO_IMAGE);
       mainWindow->LoadImage(eFile);
       delete eFile;
       if (IsLaunching()) {
          mainWindow->SimpleMode();
          if (setup->LoadIntoCenter()) mainWindow->CenterWindow();
       }   
  }
}

void PeekApp::MessageReceived(BMessage* e) {
  switch (e->what) {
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
   setup->SetFileFrame(BRect(0,0,200,400));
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
   
   setup->SetDragAction(B_COPY_TARGET);
   setup->SetDragMode(true);

   BMessage *msg = SetupNegotiationMessage(0);
   setup->SetNegotiationMessage(msg);
}

void PeekApp::SaveSetup() {
 bool k = false;
 if (setup->FullScreen()) {
    mainWindow->FullScreen();
    k = true;
  }  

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
 if (k) mainWindow->FullScreen();
 setup->SetFullScreen(false);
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
