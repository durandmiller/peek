#ifndef _PEEK_APP_H
#define _PEEK_APP_H

#include "constants.h"
#include "PeekWindow.h"
#include "OptionsWindow.h"
#include <Application.h>
#include <Roster.h>
#include <FindDirectory.h>
#include <Path.h>
#include <File.h>
#include <Entry.h>
#include <Alert.h>

class PeekApp : public BApplication {
 public:
  PeekApp();
 private:
  virtual void ReadyToRun();
  virtual void MessageReceived(BMessage*);
  virtual void AboutRequested();
  virtual void Quit();
  virtual void RefsReceived(BMessage *);
  void LoadConfiguration(PeekConfiguration*);
  void SaveConfiguration(PeekConfiguration*);
  void SetDefaults(PeekConfiguration*);
  PeekConfiguration *Setup;
  void ShowOptions();
  PeekWindow *myWindow;
  OptionsWindow *optionsWindow;
  bool loadedViaTracker;
};


#endif
