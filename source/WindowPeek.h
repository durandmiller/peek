#ifndef WINDOW_PEEK_H
#define WINDOW_PEEK_H

#include <Window.h>
#include <MenuBar.h>
#include <MenuItem.h>
#include <Screen.h>
#include <Entry.h>

#include "Setup.h"
#include "constants.h"
#include "ViewFile.h"
#include "ViewImage.h"
#include "SplitPanel.h"
#include <Background.h>
#include <FindDirectory.h>
#include <fs_attr.h>

class WindowPeek : public BWindow {

   public:
    WindowPeek(BRect, char*, Setup*, Language*);
    ViewImage *imagePane;
    ViewFile *filePane;
    SplitPanel *alles;
    void ToggleThumbnailView();
    void LoadImage(BEntry*);
    void SimpleMode();
    void FileMode();
    void FullScreen();
    void SwapModes();
    void ExecuteProgram(int32, bool);
    int32 TotalImageFiles();
       
    BMenuBar *mainMenu;
    void FollowFile(BEntry*);
    virtual void FrameMoved(BPoint);
    bool IsType(BEntry *, char*);
    void CenterWindow();
    bool IsSimple();
    BMenuItem *thumbItem;
   private:
    void MenuTick( BMessage*, bool , bool);
    void HandleMouseWheel(int32);
    void DeleteFile();
    void MakeDefault();
    bool QuitRequested();
    virtual void MessageReceived(BMessage *);
    virtual void FrameResized(float, float);
    void CaptureScreen(bool);

    void CreateLanguageMenu(BMenu*, uint32);

    BEntry* GetDesktopBackground();
    void SetDesktopBackground(int32,bool);
   
    Setup *setup;
    Language *words;
};

#endif