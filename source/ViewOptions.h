#ifndef _VIEW_OPTIONS_H
#define _VIEW_OPTIONS_H

#include <View.h>
#include <Box.h>
#include <CheckBox.h>
#include <TextControl.h>
#include <Button.h>

#define VIEW_MODE_NORMAL 	'VMNO'
#define VIEW_MODE_TILED 	'VMTI'
#define VIEW_MODE_WINDOW 	'VMWI'
#define VIEW_MODE_FULL_SCREEN	'VMFS'
#define VIEW_MODE_STRETCH 	'VMST'
#define VIEW_MODE_FILE_LIST	'VMFL'
#define VIEW_MODE_NO_BACKGROUND		'VMNB'
#define VIEW_MODE_DEFAULT_BACKGROUND	'VMDB'
#define VIEW_MODE_CHOSEN_BACKGROUND		'VMCB'
#define VIEW_MODE_CHOOSING_BACKGROUND	'VMCC'
#define VIEW_MODE_FILE_CHOSEN			'VMFC'

class ViewOptions: public BView {
  public:
   ViewOptions(BRect,char*);
   virtual void AttachedToWindow();
   void SetFileName(char*);
   char* GetFileName();
   void Change(uint32);
  private:
   BCheckBox *viewNormal,
             *viewTiled,
             *viewWindow,
             *viewStretched,
             *viewFullScreen,
             *viewFileList;
   BCheckBox *viewNoBackground,
             *viewDefaultBackground,
             *viewChosenBackground;
   BTextControl *viewBackgroundFileName;
   BButton      *viewChooseBackgroundFile;
   
};

#endif