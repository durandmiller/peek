#ifndef _FILE_OPTIONS_H
#define _FILE_OPTIONS_H

#include <View.h>
#include <Box.h>
#include <CheckBox.h>

#define FILE_RUN_FILE 	'FFRF'
#define FILE_DELETE_ALL	'FFDA'
#define FILE_CHANGE_ON_DESKTOP_LOAD	'FFCO'
#define FILE_OPEN_COMPACT	'FFOC'


class FileOptions: public BView {
  public:
   FileOptions(BRect,char*);
   virtual void AttachedToWindow();
   void Change(uint32);
  private:
   BCheckBox *fileRunFile,
             *fileDeleteAll,
             *fileChangeOnDesktopLoad,
             *fileOpenCompact;
};

#endif