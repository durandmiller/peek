#ifndef SETUP_H
#define SETUP_H

#include "Language.h"
#include <View.h>
#include <Message.h>

class Setup {
   public:
     
      void DefaultLanguage(char*);
      void RunningPath(char*);
      void CurrentPath(char*);
      void Version(char*);
      BRect WindowFrame();
      BRect FileFrame();
      int32 ViewingMode();
      int32 SlideshowMode();
      BMessage* NegotiationMessage();
      bool FollowFile();
      bool ImagesOnly();
      int ThumbSize();
      bool LoadIntoCenter();
      bool FullScreen();
      bool RunNonImageFiles();
      bool Sliding();
      unsigned long SlideshowDelay();
      long RightMouseAction();
      long LeftMouseAction();
      long MiddleMouseAction();
      long DragAction();
      bool DragMode();

      void SetDefaultLanguage(char*);
      void SetRunningPath(char*);
      void SetCurrentPath(char*);
      void SetVersion(char*);
      void SetWindowFrame(BRect);
      void SetFileFrame(BRect);
      void SetViewingMode(int32);
      void SetSlideshowMode(int32);
      void SetNegotiationMessage(BMessage*);
      void SetFollowFile(bool);
      void SetImagesOnly(bool);
      void SetThumbSize(int);
      void SetFullScreen(bool);
      void SetLoadIntoCenter(bool);
      void SetRunNonImageFiles(bool);
      void SetSliding(bool);
      void SetSlideshowDelay(unsigned long);
      void SetLeftMouseAction(long);
      void SetRightMouseAction(long);
      void SetMiddleMouseAction(long);
      void SetDragAction(long);
      void SetDragMode(bool);
      
   private:
      BMessage *negotiationMessage;
      char version[10];
      char runningPath[B_PATH_NAME_LENGTH];
      char currentPath[B_PATH_NAME_LENGTH];
      char defaultLanguage[30];
      bool fullScreen, followFile, imagesOnly, centerLoad, runNonImageFiles, sliding, dragMode;
      int32 viewingMode;
      int32 slideshowMode;
      unsigned long slideshowDelay;
      int thumbSize;
      long leftMouseAction, rightMouseAction, middleMouseAction;
      long dragAction;
      
      BRect windowFrame;
      BRect previewFrame;
      BRect imageFrame;
      BRect fileFrame;
};

#endif