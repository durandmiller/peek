#ifndef VIEW_FILE_H
#define VIEW_FILE_H

#include <View.h>
#include <NodeMonitor.h>
#include <Node.h>
#include <NodeInfo.h>
#include <Mime.h>
#include "ViewFileDir.h"
#include "ViewFileList.h"
#include "PListItem.h"
#include <OS.h>
#include <ScrollView.h>
#include "SplitPanel.h"
#include <StatusBar.h>
#include "constants.h"
#include "Setup.h"
#include "Language.h"


class ViewFile : public BView {
   public:
      ViewFile(BRect, char*, char*, Setup*, Language*);
      void ChangeDirectory( const char* );
      int32 totalOfType(char* );
      int32 Selected();
      void Select(int32);
      void Slideshow();
      void DoSlideshow();
      BEntry *EntryAt(int32);
      void threadCall(int32);
      void Notified();
      bool stillRunning, listRunning;
      int32 BuildListing();
      char currentPath[B_PATH_NAME_LENGTH];
      void SetViewColor( rgb_color);
      void Select(BEntry*);
      Language *words;
      Setup *setup;
      virtual void FrameResized(float,float);
      ViewFileList *fileList;   
   private:
      int32 prevViewMode;
      bool wasSimple;
      BRect oldFrame;
      int32 totalImages;
      ViewFileDir *dirList;
      SplitPanel *wholePanel;
      virtual void DetachedFromWindow();
      virtual void AttachedToWindow();
      thread_id selectionThread, listMakerThread, slideshowThreadID;
};


#endif

