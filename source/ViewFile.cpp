#include "ViewFile.h"
#include <Window.h>
#include <Application.h>

// THREAD FOR SLOW SELECTION

#include <Alert.h>

int32 selectionWait(void* data) {
  ViewFile *parent = (ViewFile*)data;
  int32 oldNum = 0;
  int32 veryOldNum = 0;
  while (parent->stillRunning) {
    oldNum = parent->Selected();
    snooze(600000);    
    if (oldNum == parent->Selected() && oldNum != veryOldNum) {
     veryOldNum = oldNum;
     parent->threadCall(oldNum);
    }
  }
  return B_OK;
}

int32 slideshowThread(void*data) {
  ViewFile *parent = (ViewFile*)data;
  bool firstRun = true;
  while (parent->setup->Sliding()) {

    if (firstRun == false) snooze( parent->setup->SlideshowDelay() );
                      else firstRun = false;

    if (parent->setup->Sliding()) parent->Slideshow();
  }
  return B_OK;
}

// END OF THREAD


ViewFile::ViewFile(BRect R, char* name, char* path, Setup *s, Language *w)
:  BView(R,name, B_FOLLOW_TOP_BOTTOM , B_WILL_DRAW | B_FRAME_EVENTS)
{
   setup = s;
   words = w;
   strcpy( currentPath, path);
   dirList  = new ViewFileDir ( BRect(10,10, R.Width() - 5 -  B_V_SCROLL_BAR_WIDTH,  R.Height() / 2 - 10 - B_H_SCROLL_BAR_HEIGHT), "DirList", setup, words) ;
   fileList = new ViewFileList( BRect(10, R.Height()/2 + 10, R.Width() - 5 -  B_V_SCROLL_BAR_WIDTH, R.Height() - 10 - B_H_SCROLL_BAR_HEIGHT), "FileList", setup, words);
   dirList->SetInvocationMessage(new BMessage(PEEK_DIR_INVOKED));
   fileList->SetInvocationMessage(new BMessage(PEEK_FILE_INVOKED));
   fileList->SetSelectionMessage(new BMessage(PEEK_FILE_SELECTED));

   BuildListing();

   BScrollView *dirListScroll  = new BScrollView("dirScroll",dirList, 0, B_FRAME_EVENTS, true, true);
   BScrollView *fileListScroll = new BScrollView("fileScroll",fileList, B_FOLLOW_TOP_BOTTOM, B_FRAME_EVENTS, true, true);

   wholePanel = new SplitPanel(Bounds(), "fileSplitPanel", dirListScroll, fileListScroll, BRect(5, R.Height()/2 - 5, R.Width() - 5, R.Height()/2 + 5 ), SPLIT_HORIZONTAL );

   AddChild(wholePanel);

   stillRunning = true;
   selectionThread = spawn_thread(selectionWait, "selectionThread", B_NORMAL_PRIORITY  , (void*)this);
   resume_thread(selectionThread);
   slideshowThreadID = spawn_thread(slideshowThread, "slideshowThread", B_NORMAL_PRIORITY  , (void*)this);
 
};

void ViewFile::SetViewColor(rgb_color a) {
  wholePanel->SetViewColor(a);
}

void ViewFile::ChangeDirectory(const char* path ) {
  if (strcmp(currentPath,path)!=0) {
     strcpy( currentPath, path);
     BuildListing();
  }
}

int32 ViewFile::Selected() {
  return fileList->CurrentSelection();
}

void ViewFile::Select(int32 num) {
  fileList->Select(num);
  fileList->ScrollToSelection();
}

BEntry* ViewFile::EntryAt(int32 num) {
  BEntry *bob = new BEntry();
  ((PListItem*)fileList->ItemAt(num))->GetEntry(bob);
  return ( bob );
}

#include "WindowPeek.h"

int32 ViewFile::totalOfType(char* s) {
  int32 total = 0;
  int32 i = fileList->CountItems();
  for (int32 k = 0; k < i; k ++) {
     BEntry *bob = new BEntry();
     ((PListItem*) (fileList->ItemAt(k) ))->GetEntry(bob);
     if (((WindowPeek*)Window())->IsType(bob,s)) total++;
     delete bob;
  }
 return total;
}

#include "WindowPeek.h"

void ViewFile::threadCall(int32 num) {
   if (setup->Sliding()) return;
   PListItem *sam = ((PListItem*) fileList->ItemAt(num));
   if (sam == NULL) return;
   BEntry *tempOne = new BEntry();
   if (sam->GetEntry(tempOne) == B_OK ) {

    if  (((WindowPeek*)(Window()))->imagePane->GetEntry() != tempOne )
      if ( ((WindowPeek*)Window())->IsType(tempOne, "image")==true)  {

           (Window())->Lock();
           ((WindowPeek*)(Window()))->LoadImage(tempOne);
           (Window())->Unlock();
        }   

   } 
   delete tempOne;  
}

#include <math.h>

void ViewFile::Slideshow() {
  int32 oldNum = fileList->CurrentSelection();

  BEntry *toLoad = new BEntry();
  
  if (setup->SlideshowMode() == PEEK_SLIDESHOW_DESCENDING) {
      do {
        oldNum++;
        if (oldNum > fileList->CountItems()-1) oldNum = 0;
        ((PListItem*) fileList->ItemAt(oldNum)) -> GetEntry(toLoad);
     }  while ( ((WindowPeek*)Window())->IsType(toLoad, "image") == false);
     
  }

  if (setup->SlideshowMode() == PEEK_SLIDESHOW_ASCENDING) {
      do {
        oldNum--;
        if (oldNum < 0) oldNum = fileList->CountItems() - 1;
        ((PListItem*) fileList->ItemAt(oldNum)) -> GetEntry(toLoad);
     }  while ( ((WindowPeek*)Window())->IsType(toLoad, "image") == false);
  }

  
  if (setup->SlideshowMode() == PEEK_SLIDESHOW_RANDOM) {
      do {
        oldNum = (oldNum + rand() % totalImages) % fileList->CountItems();
        ((PListItem*) fileList->ItemAt(oldNum)) -> GetEntry(toLoad);
      }  while ( (((WindowPeek*)Window())->IsType(toLoad, "image") == false) );
  }


   (Window())->Lock();
   ((WindowPeek*)(Window()))->LoadImage(toLoad);
   (Window())->Unlock();

  delete toLoad;

}

void ViewFile::DoSlideshow() {
   totalImages = totalOfType("image");
   if (totalImages < 1) return;
   if (setup->Sliding() == false) {
        wasSimple = true;

        if (setup->LoadIntoCenter() && (((WindowPeek*)Window())->IsSimple() == false ) ) {
         ((WindowPeek*)Window())->SwapModes();
         wasSimple = false;
         prevViewMode = setup->ViewingMode();
         setup->SetViewingMode(PEEK_IMAGE_WINDOW_TO_IMAGE);
         oldFrame = Window()->Frame();
        }

        setup->SetSliding(true);
        resume_thread(slideshowThreadID);
   } else {

        if (wasSimple == false) {
          setup->SetViewingMode(prevViewMode);
          if (((WindowPeek*)Window())->IsSimple() == true )  ((WindowPeek*)Window())->SwapModes();

          Window()->MoveTo( oldFrame.left, oldFrame.top );
          Window()->ResizeTo( oldFrame.Width(), oldFrame.Height() );

        }

        suspend_thread(slideshowThreadID);
        setup->SetSliding(false);
   }     
}

void ViewFile::Select(BEntry* f) {
  char name[B_FILE_NAME_LENGTH];
  char nameTwo[B_FILE_NAME_LENGTH];
  f->GetName(name);
  int32 num = fileList->CountItems();
  BEntry *temp = new BEntry();
  for (int32 i = 0; i < num; i++) {
      PListItem *sam = (PListItem*)(fileList->ItemAt(i));
      sam->GetEntry(temp);
      temp->GetName(nameTwo);
      if (strcmp(nameTwo,name) == 0) {
        fileList->Select(i);
        break;
      }
  }
  delete temp;
  fileList->ScrollToSelection();
}

void ViewFile::Notified() {
   if (setup->Sliding()) {
      setup->SetSliding(false);
      kill_thread(slideshowThreadID);
//      status_t stat;
//      wait_for_thread(slideshowThreadID, &stat);
   }
   
   PListItem *sam = ((PListItem*) dirList->ItemAt(dirList->CurrentSelection()));
   if (sam == NULL) return;
   BEntry *tempOne = new BEntry();
   
   sam->GetEntry(tempOne);
   BPath tempPath(tempOne);

   strcpy(currentPath, tempPath.Path() );

   BuildListing();
   delete tempOne;
}

#include <stdio.h>

int32 ViewFile::BuildListing() {
  setup->SetCurrentPath(currentPath);
  uint32 oldFlags = 0;    // make sure we don't mess someone else's stuff up
  if (Window() != NULL) {
    oldFlags = Window()->Flags();
    Window()->SetFlags(oldFlags | B_NOT_RESIZABLE);
  }  

  int32 counter = dirList->CountItems();
  for (int32 i=0; i < counter; i++) {
    PListItem *scaredOne = ((PListItem*)(dirList->RemoveItem( (int32) 0)));
    delete scaredOne;
  }

  counter = fileList->CountItems();
  for (int32 i=0; i < counter; i++) {
    PListItem *scaredOne = (PListItem*)fileList->RemoveItem( (int32) 0);
    delete scaredOne;
  }


  dirList->MakeEmpty();
  fileList->MakeEmpty();

  BDirectory tempDirectory(currentPath);
  if (tempDirectory.InitCheck() != B_OK) {
    if (Window() != NULL) Window()->SetFlags(oldFlags);
    return B_ERROR;
  }  
  
  node_ref thisDirNode;
  status_t stat;
  
    stop_watching(be_app_messenger);
    tempDirectory.GetNodeRef(&thisDirNode);
    stat = watch_node(&thisDirNode, B_WATCH_DIRECTORY, be_app_messenger);
    
  tempDirectory.Rewind();
  BEntry tempEntry(currentPath,true);
  tempEntry.GetParent(&tempEntry);

  if (strcmp(currentPath,"/") != 0) 
    dirList->AddItem( new PListItem( &tempEntry, ".." ) );

  while ( tempDirectory.GetNextEntry( &tempEntry, true ) == B_OK ) {
    if (tempEntry.IsDirectory()) 
      dirList->AddItem( new PListItem( &tempEntry, NULL ) );
    else {
        if (setup->ImagesOnly() == false) fileList->AddItem( new PListItem( &tempEntry, NULL) );  
                                    else if (((WindowPeek*)Window())->IsType(&tempEntry,"image")) 
                                      fileList->AddItem( new PListItem( &tempEntry, NULL) );  
     }
  }
     

  if (Window() != NULL) Window()->SetFlags(oldFlags);
  return B_OK;
}


void ViewFile::DetachedFromWindow() {
  stillRunning = false;
  kill_thread(selectionThread);
//  status_t ko;
//  wait_for_thread(selectionThread,&ko);
  if (setup->Sliding()) {
    setup->SetSliding(false);
    kill_thread(slideshowThreadID);
//    wait_for_thread(slideshowThreadID, &ko);
    setup->SetSliding(true);
  }  
}

void ViewFile::AttachedToWindow() {
  if (stillRunning == false) {
   stillRunning = true;
   selectionThread = spawn_thread(selectionWait, "selectionThread", B_NORMAL_PRIORITY  , (void*)this);
   resume_thread(selectionThread);
   slideshowThreadID = spawn_thread(slideshowThread, "slideshowThread", B_NORMAL_PRIORITY  , (void*)this);
   if (setup->Sliding()) resume_thread(slideshowThreadID);
  };
}


void ViewFile::FrameResized(float x, float y) {
  BRect R = setup->FileFrame();
  R.right = x;
  R.bottom = y + ((WindowPeek*)Window())->mainMenu->Bounds().Height();
  setup->SetFileFrame(R);
}