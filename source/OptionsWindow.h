#ifndef _OPTIONS_WINDOW_H
#define _OPTIONS_WINDOW_H

#include <Window.h>

#include "ViewOptions.h"
#include "SlideOptions.h"
#include "MouseOptions.h"
#include "FileOptions.h"
#include <Application.h>
#include <TabView.h>
#include "PeekConfiguration.h"
#include "constants.h"
#include <FilePanel.h>
#include <Path.h>

class OptionsWindow: public BWindow {
  public:
   OptionsWindow(BRect,char*, PeekConfiguration *);
   virtual void Quit();
   virtual void MessageReceived(BMessage *);
  private:
   BFilePanel *fileChooser;
   void SetMouse(uint32);
   PeekConfiguration *Setup;
   SlideOptions *SlideView;
   MouseOptions *MouseView;
   ViewOptions *ViewView;
   FileOptions *FileView;
};

#endif