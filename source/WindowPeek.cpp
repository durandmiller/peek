#include "WindowPeek.h"
#include "PeekApp.h"
#include <NodeMonitor.h>


// ------ HELPER FUNCTIONS BECAUSE I AM LAZY

BMenuItem* menuMaker(char* label, BMessage* send,char trigger, bool marked) {
  BMenuItem *bob = new BMenuItem( label, send, trigger );
  bob->SetMarked(marked);
  return bob;
}

BMenuItem* slideshowHelper( char* label, int32 delay, Setup* setup ) {
      BMessage *msg = new BMessage(PEEK_SLIDESHOW_DELAY);    msg->AddInt32("delay",delay);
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

// ------ Constructor

WindowPeek::WindowPeek( BRect R, char* name , Setup* s, Language *w)
: BWindow(R,name,B_DOCUMENT_WINDOW,B_WILL_ACCEPT_FIRST_CLICK) {

  setup = s;
  words = w;  

  // ---- MENU BAR
  mainMenu = new BMenuBar(BRect(0,0,0,0), "menuBar");

  BMenu *tempMenu, *tMenu, *bMenu;
  tempMenu = new BMenu( words->Return(L_BMENU_FILE));
  
//  UNDELETE THESE
//  tempMenu->AddSeparatorItem();
//  tempMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_FIND),  new BMessage(B_QUIT_REQUESTED) )  );
//  tempMenu->AddSeparatorItem();
  tempMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_TRASH),  new BMessage(PEEK_DELETE_FILE) , 'T' )  );
  tempMenu->AddSeparatorItem();
  tempMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_QUIT),  new BMessage(B_QUIT_REQUESTED) )  );
  
  mainMenu->AddItem(tempMenu);  

  // Options Menu

  tempMenu = new BMenu( words->Return(L_BMENU_OPTIONS) );    

    tMenu = new BMenu( words->Return( L_BMENUITEM_SLIDESHOW) );

     bMenu = new BMenu( words->Return( L_BMENUITEM_DELAY) );

       BMessage *msg;
       BMenuItem *temp;

       bMenu->AddItem( slideshowHelper( "1 s", 1, setup ) );
       bMenu->AddItem( slideshowHelper( "2 s", 2, setup ) );
       bMenu->AddItem( slideshowHelper( "4 s", 4, setup ) );
       bMenu->AddItem( slideshowHelper( "8 s", 8, setup ) );
       bMenu->AddItem( slideshowHelper( "16 s", 16, setup ) );
       bMenu->AddItem( slideshowHelper( "32 s", 32, setup ) );
       bMenu->AddItem( slideshowHelper( "1 min", 60, setup ) );
       bMenu->AddItem( slideshowHelper( "2 min", 120, setup ) );
       bMenu->AddItem( slideshowHelper( "4 min", 240, setup ) );
       bMenu->AddItem( slideshowHelper( "5 min", 300, setup ) );
       bMenu->AddItem( slideshowHelper( "10 min", 600, setup ) );


     tMenu->AddItem(bMenu);
     
     bMenu = new BMenu( words->Return( L_BMENUITEM_SEQUENCE) );
     
      
      temp = new BMenuItem( words->Return(L_BMENUITEM_DESCENDING),  				new BMessage(PEEK_SLIDESHOW_DESCENDING) ); 
       if (setup->SlideshowMode() == PEEK_SLIDESHOW_DESCENDING ) temp->SetMarked(true);
       bMenu->AddItem(  temp );            
      temp = new BMenuItem( words->Return(L_BMENUITEM_ASCENDING),  				new BMessage(PEEK_SLIDESHOW_ASCENDING) );
       if (setup->SlideshowMode() == PEEK_SLIDESHOW_ASCENDING ) temp->SetMarked(true);
       bMenu->AddItem( temp  );
      temp = new BMenuItem( words->Return(L_BMENUITEM_RANDOM),					  	new BMessage(PEEK_SLIDESHOW_RANDOM) );
       if (setup->SlideshowMode() == PEEK_SLIDESHOW_RANDOM) temp->SetMarked(true);       
       bMenu->AddItem( temp  );

     tMenu->AddItem(bMenu);
     
     tMenu->AddSeparatorItem();

      temp = new BMenuItem( words->Return(L_BMENUITEM_LOAD_INTO_CENTER),  				new BMessage(PEEK_LOAD_INTO_CENTER) ) ;
      if (setup->LoadIntoCenter()) temp->SetMarked(true);
       tMenu->AddItem( temp  );            
       
     
   tempMenu->AddItem(tMenu);

    tMenu = new BMenu( words->Return( L_BMENU_LANGUAGE) );

    CreateLanguageMenu(tMenu, PEEK_LANGUAGE_CHANGE);
     
   tempMenu->AddItem(tMenu);
   
    tMenu = new BMenu( words->Return( L_BMENUITEM_MOUSE) );

         bMenu = new BMenu ( words->Return(L_BMENUITEM_MAPPING) );
         
         BMenu *cMenu;
         
           cMenu = new BMenu ( words->Return(L_BMENUITEM_LEFT_BUTTON) );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_SCROLLING),  0, P_SCROLLING,  setup)  );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_DRAGGING),   0, P_DRAGGING,   setup)  );       
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_CLIPPING),   0, P_CLIPPING,   setup)  );       
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_POPUP_MENU), 0, P_POPUPMENU,  setup)  );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_OPEN_NEW),   0, P_OPENNEW,    setup)  );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_FULL_SCREEN),0, P_FULLSCREEN, setup)  );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_HIDE_FILES), 0, P_HIDEFILES,  setup)  );                  

         bMenu->AddItem(cMenu);

         cMenu = new BMenu ( words->Return(L_BMENUITEM_MIDDLE_BUTTON) );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_SCROLLING),  1, P_SCROLLING,  setup)  );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_DRAGGING),   1, P_DRAGGING,   setup)  );       
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_CLIPPING),   1, P_CLIPPING,   setup)  );       
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_POPUP_MENU), 1, P_POPUPMENU,  setup)  );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_OPEN_NEW),   1, P_OPENNEW,    setup)  );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_FULL_SCREEN),1, P_FULLSCREEN, setup)  );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_HIDE_FILES), 1, P_HIDEFILES,  setup)  );                  
         bMenu->AddItem(cMenu);

         cMenu = new BMenu ( words->Return(L_BMENUITEM_RIGHT_BUTTON) );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_SCROLLING),  2, P_SCROLLING,  setup)  );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_DRAGGING),   2, P_DRAGGING,   setup)  );       
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_CLIPPING),   2, P_CLIPPING,   setup)  );       
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_POPUP_MENU), 2, P_POPUPMENU,  setup)  );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_OPEN_NEW),   2, P_OPENNEW,    setup)  );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_FULL_SCREEN),2, P_FULLSCREEN, setup)  );
           cMenu->AddItem(  mouseHelper( words->Return(L_BMENUITEM_HIDE_FILES), 2, P_HIDEFILES,  setup)  );                  
         bMenu->AddItem(cMenu);


      tMenu->AddItem(bMenu);
     
         bMenu = new BMenu( words->Return( L_BMENUITEM_MOUSE_DRAGGING) );

         msg = new BMessage( PEEK_DRAG_MODE );  msg->AddInt32("action",B_COPY_TARGET);
         temp = new BMenuItem( words->Return(L_BMENUITEM_MOUSE_COPY), msg );
         if (setup->DragAction() == B_COPY_TARGET) temp->SetMarked(true);
         bMenu->AddItem( temp );       

         msg = new BMessage( PEEK_DRAG_MODE );  msg->AddInt32("action",B_MOVE_TARGET);
         temp = new BMenuItem( words->Return(L_BMENUITEM_MOUSE_MOVE), msg );
         if (setup->DragAction() == B_MOVE_TARGET) temp->SetMarked(true);
         bMenu->AddItem(  temp  );

         msg = new BMessage( PEEK_DRAG_MODE );  msg->AddInt32("action",B_LINK_TARGET);
         temp = new BMenuItem( words->Return(L_BMENUITEM_MOUSE_LINK), msg );
         if (setup->DragAction() == B_LINK_TARGET) temp->SetMarked(true);
         bMenu->AddItem( temp  );

         msg = new BMessage( PEEK_DRAG_MODE );  msg->AddInt32("action",B_TRASH_TARGET);
         temp = new BMenuItem( words->Return(L_BMENUITEM_MOUSE_TRASH), msg );
         if (setup->DragAction() == B_TRASH_TARGET) temp->SetMarked(true);         
         bMenu->AddItem( temp );

         msg = new BMessage( PEEK_DRAG_MODE );  msg->AddInt32("action",0);
         temp = new BMenuItem( words->Return(L_BMENUITEM_MOUSE_NONE), msg );
         if (setup->DragAction() == 0) temp->SetMarked(true);         
         bMenu->AddItem( temp );

      tMenu->AddItem(bMenu);

      tMenu->AddSeparatorItem();
      temp = new BMenuItem( words->Return(L_BMENUITEM_MOUSE_SWAP), new BMessage(PEEK_DRAG_SWITCH) );
      if (setup->DragMode()) temp->SetMarked(true);
      tMenu->AddItem( temp  );
     
   tempMenu->AddItem(tMenu);
 
       bMenu = new BMenu( words->Return(L_BMENUITEM_FILE_LIST) );
       
         temp = new BMenuItem( words->Return(L_BMENUITEM_EXEC_NON_IMAGE), new BMessage(PEEK_EXEC_NON) );
         if (setup->RunNonImageFiles()) temp->SetMarked(true);
         bMenu->AddItem( temp );
         temp = new BMenuItem( words->Return(L_BMENUITEM_TOGGLE_IMAGES_ONLY),  				new BMessage(PEEK_TOGGLE_IMAGES_ONLY) );
         if (setup->ImagesOnly()) temp->SetMarked(true);
         bMenu->AddItem( temp );

      tempMenu->AddItem( bMenu );

       bMenu = new BMenu( words->Return(L_BMENUITEM_MISC) );
       
         cMenu = new BMenu( words->Return( L_BMENUITEM_THUMB_SIZE) );

           msg = new BMessage(PEEK_THUMB_CHANGE); msg->AddInt32("size",16);

           cMenu->AddItem( thumbHelper( "16x16", 16, setup) );
           cMenu->AddItem( thumbHelper( "32x32", 32, setup) );
           cMenu->AddItem( thumbHelper( "64x64", 64, setup) );
           cMenu->AddItem( thumbHelper( "128x128", 128, setup) );
           cMenu->AddItem( thumbHelper( "256x256", 256, setup) );
           cMenu->AddItem( thumbHelper( "512x512", 512, setup) );                                 

        bMenu->AddItem( cMenu );

      tempMenu->AddItem( bMenu );

 
      tempMenu->AddSeparatorItem();
      tempMenu->AddItem( new BMenuItem( words->Return(L_BMENUITEM_MAKE_DEFAULT), new BMessage(PEEK_MAKE_DEFAULT) )  );             
      tempMenu->AddSeparatorItem();
      tempMenu->AddItem( new BMenuItem( words->Return(L_BMENUITEM_SAVE_OPTIONS), new BMessage(PEEK_SAVE_OPTIONS) )  );       



  mainMenu->AddItem(tempMenu);

  // Image Menu

  tempMenu = new BMenu( words->Return(L_BMENU_IMAGE) );
 
      tMenu = new BMenu( words->Return(L_BMENUITEM_SET_DESKTOP) );

         bMenu = new BMenu ( words->Return(L_BMENUITEM_CURRENT) );
         bMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_TILED),  new BMessage(PEEK_DESKTOP_TILE_ONE) )  );       
         bMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_CENTERED),  new BMessage(PEEK_DESKTOP_CENTER_ONE) )  );       
         bMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_SCALED),  new BMessage(PEEK_DESKTOP_SCALE_ONE) )  );       
         bMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_MANUAL),  new BMessage(PEEK_DESKTOP_MANUAL_ONE) )  );       

      tMenu->AddItem(bMenu);

         bMenu = new BMenu ( words->Return(L_BMENUITEM_ALL) );
         bMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_TILED),  new BMessage(PEEK_DESKTOP_TILE_ALL) )  );       
         bMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_CENTERED),  new BMessage(PEEK_DESKTOP_CENTER_ALL) )  );       
         bMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_SCALED),  new BMessage(PEEK_DESKTOP_SCALE_ALL) )  );       
         bMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_MANUAL),  new BMessage(PEEK_DESKTOP_MANUAL_ALL) )  );       
 
      tMenu->AddItem(bMenu);
  tempMenu->AddItem(  tMenu  );

  tempMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_LOAD_DESKTOP),  new BMessage(PEEK_LOAD_DESKTOP) )  );

     tMenu = new BMenu( words->Return(L_BMENUITEM_SCREEN_CAPTURE) ); 
     tMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_WITHOUT_PEEK),  new BMessage(PEEK_SCREEN_CAPTURE_WITHOUT), 'M' )  );
     tMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_WITH_PEEK),  new BMessage(PEEK_SCREEN_CAPTURE_WITH) )  );

  tempMenu->AddItem( tMenu );
   
  mainMenu->AddItem(tempMenu);


  tempMenu = new BMenu( words->Return(L_BMENU_VIEW) );    

     tMenu = new BMenu( words->Return( L_BMENUITEM_VIEWING_MODES) );

   

     temp = new BMenuItem( words->Return(L_BMENUITEM_NORMAL),  				new BMessage(PEEK_TRIGGER_IMAGE_NORMAL) ,'1');
     if (setup->ViewingMode() == PEEK_IMAGE_NORMAL) temp->SetMarked(true);
     tMenu->AddItem( temp );
     temp = new BMenuItem( words->Return(L_BMENUITEM_TILED),  				new BMessage(PEEK_TRIGGER_IMAGE_TILE) ,'2');
     if (setup->ViewingMode() == PEEK_IMAGE_TILE) temp->SetMarked(true);
     tMenu->AddItem( temp );
     temp = new BMenuItem( words->Return(L_BMENUITEM_STRETCHED_TO_WINDOW),  	new BMessage(PEEK_TRIGGER_IMAGE_SCALE) ,'3');
     if (setup->ViewingMode() == PEEK_IMAGE_SCALE_TO_WINDOW) temp->SetMarked(true);     
     tMenu->AddItem( temp );
     temp = new BMenuItem( words->Return(L_BMENUITEM_WINDOW_RESIZED),  		new BMessage(PEEK_TRIGGER_IMAGE_WINDOW) ,'4');
     if (setup->ViewingMode() == PEEK_IMAGE_WINDOW_TO_IMAGE) temp->SetMarked(true);          
     tMenu->AddItem( temp );
     tMenu->AddSeparatorItem();
     thumbItem = new BMenuItem( words->Return(L_BMENUITEM_THUMBNAIL_VIEW),  		new BMessage(PEEK_TRIGGER_IMAGE_THUMBNAILS), '0' );
     tMenu->AddItem( thumbItem  );

     tempMenu->AddItem(tMenu);

     tempMenu->AddSeparatorItem();

     temp = new BMenuItem( words->Return(L_BMENUITEM_TOGGLE_FULL_SCREEN),  new BMessage(PEEK_TOGGLE_FULL_SCREEN) , 'F');
     if (setup->FullScreen()) temp->SetMarked(true);
     tempMenu->AddItem( temp );
     temp = new BMenuItem( words->Return(L_BMENUITEM_TOGGLE_FILE_LIST),  new BMessage(PEEK_TOGGLE_FILE_LIST) , 'H');
     temp->SetMarked(true);
     tempMenu->AddItem( temp );
     temp = new BMenuItem( words->Return(L_BMENUITEM_TOGGLE_SLIDE_SHOW),  new BMessage(PEEK_TOGGLE_SLIDE_SHOW) , 'S');
     if (setup->Sliding()) temp->SetMarked(true);
     tempMenu->AddItem( temp );


  mainMenu->AddItem(tempMenu);


  tempMenu = new BMenu( words->Return(L_BMENU_HELP) );
  tempMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_ABOUT),  new BMessage(B_ABOUT_REQUESTED) )  );
  tempMenu->AddItem(  new BMenuItem( words->Return(L_BMENUITEM_DOCUMENTATION),  new BMessage(PEEK_DOCUMENTATION) )  );

  mainMenu->AddItem(tempMenu);
  
  AddChild(mainMenu);
  // ---- END OF MENU BAR


  if (setup->FileFrame().top == 0)  setup->SetFileFrame( BRect( setup->FileFrame().left, mainMenu->Bounds().Height() + 1,  setup->FileFrame().right, Bounds().bottom));
  filePane = new ViewFile( BRect( setup->FileFrame().left,setup->FileFrame().top, setup->FileFrame().right, Bounds().bottom) , "fileFrame", "/boot/home" , setup, words);

  imagePane = new ViewImage( 
                     BRect( setup->FileFrame().right + 12,setup->FileFrame().top,Bounds().right,Bounds().bottom),
                     "imagePane",
                     setup,
                     words);
                     
  alles = new SplitPanel( Bounds(), "alles", filePane, imagePane, 
                  BRect(setup->FileFrame().right+1, setup->FileFrame().top, setup->FileFrame().right + 11, Bounds().bottom)  , 
                  SPLIT_VERTICAL);

  alles->SetViewColor( mainMenu->ViewColor() );
  AddChild( alles );
  filePane->SetViewColor( mainMenu->ViewColor() );
  setup->SetFullScreen(false);
}

bool WindowPeek::QuitRequested() {
  be_app->PostMessage(B_QUIT_REQUESTED);
  return true;
}

void WindowPeek::LoadImage(BEntry* e) {
   Lock();
   imagePane->LoadImage(e);
   if (setup->LoadIntoCenter()) CenterWindow();
   Unlock();
   UpdateIfNeeded();
}

// --------------------------

void WindowPeek::SimpleMode() {
  if (alles == NULL) return;
  Lock();

  BEntry *file;
  if (imagePane->GetEntry() != NULL) file = new BEntry(*imagePane->GetEntry());
                               else  file = NULL;
  alles->RemoveChild(filePane);
  RemoveChild(alles);
  delete alles;
  alles = NULL;

  imagePane = new ViewImage( BRect(0, mainMenu->Bounds().Height()+1, Bounds().Width(), Bounds().bottom),
                     "imagePane",
                     setup,
                     words);

  filePane->Hide();
  AddChild(imagePane);
  AddChild(filePane);
  if (file != NULL) {
        imagePane->LoadImage(file);
        delete file;
  }

  Unlock();  
}

void WindowPeek::FileMode() {
  if (alles != NULL) return;
  Lock();

  BEntry *file;
  if (imagePane->GetEntry() != NULL) file = new BEntry(*imagePane->GetEntry());
                               else  file = NULL;
  RemoveChild(filePane);
  RemoveChild(imagePane);
  delete imagePane;
  
  filePane->Show();

  imagePane = new ViewImage( 
                     BRect( setup->FileFrame().right + 12,setup->FileFrame().top,Bounds().right,Bounds().bottom),
                     "imagePane",
                     setup,
                     words);
                     
  alles = new SplitPanel( Bounds(), "alles", filePane, imagePane, 
                  BRect(setup->FileFrame().right+1, setup->FileFrame().top, setup->FileFrame().right + 11, Bounds().bottom)  , 
                  SPLIT_VERTICAL);

  alles->SetViewColor( mainMenu->ViewColor() );
  AddChild( alles );


  if (file != NULL) {
        imagePane->LoadImage(file);
        delete file;
  }

  Unlock();
}

void WindowPeek::SwapModes() {
  if (alles==NULL) FileMode();
   else SimpleMode();
}

void WindowPeek::FullScreen() {
  if (setup->FullScreen()) {
      setup->SetFullScreen(false);
      SetFlags(0);
      MoveTo( setup->WindowFrame().left, setup->WindowFrame().top );
      ResizeTo(setup->WindowFrame().Width(),setup->WindowFrame().Height());
  } else {
      setup->SetFullScreen(true);
      SetFlags(B_NOT_RESIZABLE);
      BScreen *screen = new BScreen();
      MoveTo(0,0);
      ResizeTo(screen->Frame().Width(),screen->Frame().Height());
      delete screen;
  }
}

// --------------------------

bool WindowPeek::IsSimple() {
  if (alles != NULL) return false;
  return true;
}

// --------------------------

void WindowPeek::FollowFile(BEntry* file) {
  if (file == NULL) return;

  BPath *bpath;
  
  if (file->IsDirectory()) {
     bpath = new BPath(file);
  } else {
    BEntry *temp = new BEntry();
    file->GetParent(temp);
    bpath = new BPath(temp);
    delete temp;
  }

  filePane->ChangeDirectory(bpath->Path());
  filePane->Select(file);
  delete bpath;
}

// CenterWindow

void WindowPeek::CenterWindow() {
   if (setup->Sliding() == false) return;
   if (setup->FullScreen()) return;
   BScreen *sam = new BScreen();
   float left = sam->Frame().Width() / 2 - imagePane->Width()/2;
   float top = sam->Frame().Height() / 2 - imagePane->Height()/2;
   if (top < 30) top = 30;
   if (left < 30) left = 30;
   MoveTo(left,top);
   delete sam;
}

// global stuff

bool WindowPeek::IsType(BEntry *file, char* str) {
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


// ------------------------

void WindowPeek::CreateLanguageMenu(BMenu* menu, uint32 bmsg) {
  if (menu == NULL) return;
  char dir[B_PATH_NAME_LENGTH];
  setup->RunningPath(dir);
  strcat(dir,"/languages/");
  
  BDirectory *langDir = new BDirectory(dir);
  if (langDir->InitCheck() != B_OK) return;
  langDir->Rewind();

  int32 number = langDir->CountEntries();

  for (int32 i = 0; i < number; i ++) {
     BMessage *msg = new BMessage(bmsg);
     BEntry *pos = new BEntry();
     langDir->GetNextEntry(pos);
     pos->GetName(dir);
     msg->AddString("filename",dir);
     menu->AddItem(  new BMenuItem( dir,  msg) );            
     delete pos;
  }
  
  delete langDir;

}

void WindowPeek::CaptureScreen(bool h) {
  Lock();
  if (!h) Hide();
   BScreen desk;
   BBitmap *screenDump;
   UpdateIfNeeded();
   snooze(1000000);  // safety snooze to ensure the screen is all refreshed.  Perhaps is should be larger to account for slower systems?
   desk.GetBitmap(&screenDump);
   imagePane->LoadImage(screenDump);  
   delete screenDump;
  if (!h) Show();
  Unlock();
}


BEntry* WindowPeek::GetDesktopBackground() {
 BEntry *answer = NULL;

 BMessage msg;
 BPath *desktopPath = new BPath();
 find_directory(B_DESKTOP_DIRECTORY,desktopPath);
 BDirectory *desktopDirectory = new BDirectory(desktopPath->Path());

 if (desktopDirectory->InitCheck() == B_OK) {
   attr_info d_info;
   if (desktopDirectory->GetAttrInfo(B_BACKGROUND_INFO,&d_info) == B_OK) {

        char buffer[d_info.size];
        desktopDirectory->ReadAttr(B_BACKGROUND_INFO,d_info.type,0,buffer,d_info.size);

        if (msg.Unflatten(buffer) == B_OK) {
          long int workspaceNum = 0;     
           while ( (( msg.FindInt32(B_BACKGROUND_WORKSPACES,workspaceNum)) & Workspaces()) != Workspaces()  &&
                   ((uint32) msg.FindInt32(B_BACKGROUND_WORKSPACES,workspaceNum)) != 0
                   ) workspaceNum++;
            if ( (uint32)msg.FindInt32(B_BACKGROUND_WORKSPACES,workspaceNum) != 0) answer = new BEntry(msg.FindString(B_BACKGROUND_IMAGE,workspaceNum));
        }
   }
 } 

 delete desktopPath;
 delete desktopDirectory;

 return answer;
}

#include <Roster.h>

void WindowPeek::SetDesktopBackground(int32 mode,bool all) {
 BEntry *file = imagePane->GetEntry();  // NB!!!! DON"T DELETE file AGAIN. NOT OURS
 if (file == NULL) return;

 BMessage msg,reply, wakeup;

 BPath *desktopPath = new BPath();
 find_directory(B_DESKTOP_DIRECTORY,desktopPath);
 BDirectory *desktopDirectory = new BDirectory(desktopPath->Path());

 if (desktopDirectory->InitCheck() == B_OK) {
   attr_info d_info;                             
   if (desktopDirectory->GetAttrInfo(B_BACKGROUND_INFO,&d_info) == B_OK) {
       // gather our info together
        char buffer[d_info.size];       
        if (all == false) {
             desktopDirectory->ReadAttr(B_BACKGROUND_INFO,d_info.type,0,buffer,d_info.size);
             msg.Unflatten(buffer);
        }      


       char fileName[B_FILE_NAME_LENGTH];
       BPath tempPath;
       file->GetPath(&tempPath);
       strcpy(fileName,tempPath.Path());
       int32 places = B_ALL_WORKSPACES;
       if (!all) places = Workspaces();
       // convert
       
       // first remove existing information

       long int workspaceNum = 0;
       int32 dummy = 0;

       uint32 sam;
 
       sam  =  msg.FindInt32(B_BACKGROUND_WORKSPACES,workspaceNum,&dummy);
       while ( 
               ( msg.FindInt32(B_BACKGROUND_WORKSPACES,workspaceNum,&dummy) == B_OK)  &&
               ((dummy & places) != places )
             ) workspaceNum++;

        if (msg.FindInt32(B_BACKGROUND_WORKSPACES,workspaceNum,&dummy) == B_OK) {
            // found it!  there's a desktop thingy already. remove it. It's at workspaceNum
           if (dummy == places ) {
             msg.ReplaceString( B_BACKGROUND_IMAGE, workspaceNum, fileName);
             msg.ReplaceInt32( B_BACKGROUND_WORKSPACES, workspaceNum, places);
             msg.ReplaceInt32( B_BACKGROUND_MODE, workspaceNum, mode);
             msg.ReplacePoint( B_BACKGROUND_ORIGIN, workspaceNum, BPoint(0,0));
             msg.ReplaceBool( B_BACKGROUND_ERASE_TEXT, workspaceNum, true);
           } else {
             msg.ReplaceInt32( B_BACKGROUND_WORKSPACES, workspaceNum, msg.FindInt32(B_BACKGROUND_WORKSPACES,workspaceNum) - places);

             msg.AddString( B_BACKGROUND_IMAGE, fileName);
             msg.AddInt32( B_BACKGROUND_WORKSPACES, places);
             msg.AddInt32( B_BACKGROUND_MODE, mode);
             msg.AddPoint( B_BACKGROUND_ORIGIN, BPoint(0,0));
             msg.AddBool( B_BACKGROUND_ERASE_TEXT, true);

           }
              
         } else {
           // okay, add the info. Nothing there.
             msg.AddString( B_BACKGROUND_IMAGE, fileName);
             msg.AddInt32( B_BACKGROUND_WORKSPACES, places);
             msg.AddInt32( B_BACKGROUND_MODE, mode);
             msg.AddPoint( B_BACKGROUND_ORIGIN, BPoint(0,0));
             msg.AddBool( B_BACKGROUND_ERASE_TEXT, true);
         }

        char buffer2[msg.FlattenedSize()];
        msg.Flatten(buffer2, msg.FlattenedSize());
        desktopDirectory->WriteAttr(B_BACKGROUND_INFO,d_info.type,0,buffer2,msg.FlattenedSize());
    }
 }

 delete desktopPath;
 delete desktopDirectory;

 // wake up tracker
 wakeup.what = B_RESTORE_BACKGROUND_IMAGE;
 BMessenger("application/x-vnd.Be-TRAK").SendMessage(&wakeup,&reply);

 if (mode == B_BACKGROUND_MODE_USE_ORIGIN) be_roster->Launch("application/x-vnd.Be-BACK");
}


void WindowPeek::ToggleThumbnailView() {
  if (setup->ViewingMode() == PEEK_IMAGE_THUMBNAILS) {
   setup->SetViewingMode(PEEK_IMAGE_NORMAL);
   thumbItem->SetMarked(false);
   imagePane->Clear();
   imagePane->Refresh();
   filePane->threadCall(filePane->Selected());  // 'cos it's basically the same as loading the image
  }  else {
   char path[B_PATH_NAME_LENGTH];
   setup->CurrentPath(path);
   imagePane->CreateThumbImage(path);
   setup->SetViewingMode(PEEK_IMAGE_THUMBNAILS);   
   thumbItem->SetMarked(true);
  }
}

void WindowPeek::FrameMoved(BPoint a) {
  if (setup->FullScreen() == false) setup->SetWindowFrame( BRect(a.x, a.y, setup->WindowFrame().Width() + a.x, a.y + setup->WindowFrame().Height()));
}

void WindowPeek::FrameResized(float x, float y) {
   if (setup->FullScreen() == false) setup->SetWindowFrame(Frame());
}


#include <Alert.h>

int32 WindowPeek::TotalImageFiles() {
   return filePane->totalOfType("image");
}
#include <stdio.h>

void WindowPeek::ExecuteProgram( int32 num , bool check = false) {
   if (filePane->Selected() < 0) return;
   if (check)  if (setup->RunNonImageFiles() == false) return;
   BEntry *target = filePane->EntryAt( filePane->Selected() );

   if (check) if (IsType(target,"image")) {
                   delete target;
                   return;
                  }

   entry_ref temp;
   target->GetRef(&temp);
   be_roster->Launch(&temp);
   delete target;
}

void WindowPeek::MakeDefault() {
  if ( 
  (
  new BAlert("check", 
               words->Return(L_CHECK_DEFAULT),
               words->Return(L_YES), 
               words->Return(L_NO) ) )
          ->Go()  
   
   != 0 ) return;


    translator_id *list;
    int32 num;
    BTranslatorRoster::Default()->GetAllTranslators(&list,&num);
 
      for (int i=0; i < num; i++) {
         int32 numOfTypes;
         const translation_format *in_types,*out_types;            // WE'RE LOOKING FOR ALL TYPES THAT CAN CONVERT TO BBITMAP
         BTranslatorRoster::Default()->GetOutputFormats(list[i],&in_types,&numOfTypes);
         
         for (int j = 0; j <numOfTypes; j++) {
          if (in_types[j].type == B_TRANSLATOR_BITMAP) {
             BTranslatorRoster::Default()->GetInputFormats(list[i],&out_types,&numOfTypes);
              for (int po = 0; po < numOfTypes; po ++) 
                if (out_types[po].type != B_TRANSLATOR_BITMAP) {
                       BMimeType *bob = new BMimeType(out_types[po].MIME);
                       bob->SetPreferredApp("application/x-vnd.Peek",B_OPEN);
                       delete bob;
                 }   
              break;
          }
         }
      }

}

void WindowPeek::DeleteFile() {
  entry_ref doomedFile;
  
  BEntry *doomed = imagePane->GetEntry();
  if (doomed == NULL) return;

  BPath *trashPath = new BPath(); 
 
  if (find_directory(B_TRASH_DIRECTORY,trashPath) == B_OK) {
     BDirectory *trashDirectory = new BDirectory(trashPath->Path());
     doomed->MoveTo(trashDirectory);     
     delete trashDirectory;
     imagePane->Clear();
     imagePane->Refresh();
 }   
  
// delete doomed      <- crashes Peek? yes. why? dunno
  delete trashPath;
}

void WindowPeek::HandleMouseWheel(int32 ychange) {
  if (ychange == 0) return;
  if (ychange > 0)
     filePane->Select( filePane->Selected() + 1 );
      else if (ychange < 0)
        filePane->Select( filePane->Selected() - 1 );
  filePane->fileList->ScrollToSelection();
}

void WindowPeek::MessageReceived(BMessage* e) {
  switch (e->what) {
    case B_MOUSE_WHEEL_CHANGED: HandleMouseWheel(e->FindFloat("be:wheel_delta_y")); break;
    case B_NODE_MONITOR: filePane->BuildListing(); break;
    case PEEK_DIR_INVOKED: filePane->Notified(); break;
    case PEEK_FILE_INVOKED: if (setup->RunNonImageFiles()) ExecuteProgram( filePane->Selected(), true ); break;
    case PEEK_DELETE_FILE: DeleteFile(); break;
    case PEEK_FILE_SELECTED: {
                                if (setup->Sliding()) {
                                 BEntry *sam = filePane->EntryAt( filePane->Selected() );
                                 LoadImage(sam);
                                 delete sam;
                                }
                               break;
                             }
    case PEEK_SLIDESHOW_ASCENDING: { 
                                      setup->SetSlideshowMode(PEEK_SLIDESHOW_ASCENDING); 
                                      MenuTick( e, true , true);
                                      break;
                                    }  
    case PEEK_SLIDESHOW_DESCENDING: { 
                                      setup->SetSlideshowMode(PEEK_SLIDESHOW_DESCENDING); 
                                      MenuTick( e, true , true);
                                      break;
                                     } 
    case PEEK_SLIDESHOW_RANDOM:     {
                                       setup->SetSlideshowMode(PEEK_SLIDESHOW_RANDOM); 
                                       MenuTick( e, true , true);
                                       break;
                                    }   
    case PEEK_SLIDESHOW_DELAY: {
                                  int32 delay = e->FindInt32("delay");
                                  setup->SetSlideshowDelay(delay * 1000000);
                                  MenuTick( e, true , true);
                                  break;
                                }


    // desktop stuff
    case PEEK_LOAD_DESKTOP:  {  BEntry *background = GetDesktopBackground();
                                if (background != NULL) {imagePane->LoadImage(background); delete background;}
                                break;
                             }  
    case PEEK_DESKTOP_TILE_ALL:    SetDesktopBackground(B_BACKGROUND_MODE_TILED, true); break;
    case PEEK_DESKTOP_SCALE_ALL:   SetDesktopBackground(B_BACKGROUND_MODE_SCALED, true); break;
    case PEEK_DESKTOP_CENTER_ALL:  SetDesktopBackground(B_BACKGROUND_MODE_CENTERED, true); break;
    case PEEK_DESKTOP_MANUAL_ALL:  SetDesktopBackground(B_BACKGROUND_MODE_USE_ORIGIN, true); break;

    case PEEK_DESKTOP_TILE_ONE:    SetDesktopBackground(B_BACKGROUND_MODE_TILED, false); break;
    case PEEK_DESKTOP_SCALE_ONE:   SetDesktopBackground(B_BACKGROUND_MODE_SCALED, false); break;
    case PEEK_DESKTOP_CENTER_ONE:  SetDesktopBackground(B_BACKGROUND_MODE_CENTERED, false); break;
    case PEEK_DESKTOP_MANUAL_ONE:  SetDesktopBackground(B_BACKGROUND_MODE_USE_ORIGIN, false); break;

    // viewing modes
    case PEEK_TRIGGER_IMAGE_TILE:    {
                                       setup->SetViewingMode(PEEK_IMAGE_TILE);  
                                       imagePane->Refresh(); 
                                       MenuTick( e, true , true);
                                       break;
                                      } 
    case PEEK_TRIGGER_IMAGE_SCALE:   {
                                       setup->SetViewingMode(PEEK_IMAGE_SCALE_TO_WINDOW); 
                                       imagePane->Refresh(); 
                                       MenuTick( e, true , true);
                                       break;
                                      } 
    case PEEK_TRIGGER_IMAGE_WINDOW:  { 
                                       setup->SetViewingMode(PEEK_IMAGE_WINDOW_TO_IMAGE); 
                                       imagePane->ResizeToImage();  
                                       imagePane->Refresh(); 
                                       MenuTick( e, true , true);
                                       break;
                                      } 
    case PEEK_TRIGGER_IMAGE_NORMAL:  { 
                                       setup->SetViewingMode(PEEK_IMAGE_NORMAL);  
                                       imagePane->Refresh(); 
                                       MenuTick( e, true , true);
                                       break;
                                     }  
        // thumbnail view
    case PEEK_TRIGGER_IMAGE_THUMBNAILS:  {  
                                             ToggleThumbnailView(); 
                                             break;
                                          }   

   
     // things
     case PEEK_SCREEN_CAPTURE_WITHOUT:  CaptureScreen(false); break;
     case PEEK_SCREEN_CAPTURE_WITH:  CaptureScreen(true); break;

     // other things
     case PEEK_TOGGLE_FILE_LIST:   {    
                                        SwapModes(); 
                                        MenuTick( e, (alles != NULL) , false);
                                        break;
                                    }    
     case PEEK_TOGGLE_FULL_SCREEN:   {   
                                        FullScreen(); 
                                        MenuTick( e, setup->FullScreen() , false);
                                        break; 
                                      }  
     case PEEK_TOGGLE_SLIDE_SHOW:	{
                                       filePane->DoSlideshow(); 
                                       MenuTick( e, setup->Sliding() , false);
                                       break;
                                     }  
     case PEEK_TOGGLE_IMAGES_ONLY:	{  
                                      setup->SetImagesOnly(! setup->ImagesOnly()); 
                                      filePane->BuildListing(); 
                                      MenuTick( e, setup->ImagesOnly() , false);
                                      break;
                                    }  

     case PEEK_MOUSE_CHANGE:	{
     							 int32 button = e->FindInt32("button");
     							 int32 action = e->FindInt32("action");
     							 if (button == 0) setup->SetLeftMouseAction(action);
     							 if (button == 1) setup->SetMiddleMouseAction(action);
      							 if (button == 2) setup->SetRightMouseAction(action);
                                 MenuTick( e, true , true);
    							 break;
     							}
    case PEEK_DRAG_MODE:	{
                                int32 action = e->FindInt32("action");
                                setup->SetDragAction(action);
                                MenuTick( e, true , true);
                                break;
    						}
    case PEEK_DRAG_SWITCH:	{   
                                setup->SetDragMode(! setup->DragMode() );
                                MenuTick( e, setup->DragMode() , false);
                                break;
    						}
    						
    case PEEK_SAVE_OPTIONS:	{  ((PeekApp*)be_app)->SaveSetup(); break; }
    case PEEK_MAKE_DEFAULT: MakeDefault(); break;
    case PEEK_EXEC_NON:	{
						  setup->SetRunNonImageFiles( ! setup->RunNonImageFiles()) ;
                          MenuTick( e, setup->RunNonImageFiles() , false);
						  break;
    					}

    case PEEK_LOAD_INTO_CENTER:	{
						  setup->SetLoadIntoCenter( ! setup->LoadIntoCenter()) ;
                          MenuTick( e, setup->LoadIntoCenter() , false);
						  break;
    					}

    case PEEK_THUMB_CHANGE: {
                           int32 size = e->FindInt32("size");
                           setup->SetThumbSize(size);
                           MenuTick( e, true , true);
                           break;
                         }    
    						

    case PEEK_LANGUAGE_CHANGE:
    case B_ABOUT_REQUESTED:    
    case PEEK_DOCUMENTATION:   be_app->PostMessage(e);  break;
    default: BWindow::MessageReceived(e); break;
  }
}

void WindowPeek::MenuTick( BMessage* e, bool tick, bool clean) {
                          void *bob = NULL;
                          e->FindPointer("source", &bob);
                          ((BMenuItem*)(bob))->SetMarked(tick);
                          BMenuItem *target = ((BMenuItem*)(bob));

                          if (clean) {
                            BMenu *mapa = ((BMenuItem*)(bob))->Menu();
                            
                            int32 num = mapa->CountItems();
                            
                             for (int i = 0; i < num; i++) {
                                if (mapa->ItemAt(i) != target ) {
                                  mapa->ItemAt(i) -> SetMarked(false);   
                                }
                             } 
                          }

}