#ifndef CONVERT_BOX_H
#define CONVERT_BOX_H

#include <StringView.h>
#include <String.h>
#include <Window.h>
#include <StatusBar.h>
#include <List.h>
#include <Button.h>
#include <CheckBox.h>
#include <Message.h>
#include <Node.h>
#include <NodeInfo.h>
#include <Mime.h>


#define OKBUTTON		'okay'
#define CANCELBUTTON	'nope'
#define DEATH			'dead'

class ConvertBox : public BWindow {

  public:
      ConvertBox(int32, BRect , BString *, BList *);
      virtual void Quit();
  private:
      bool IsType(BEntry *file, char* str);
      virtual void MessageReceived(BMessage *);
      BList *RefList();
      void Action();

      BString* GetFileName( BEntry * );
      BCheckBox *removeExt, *appendExt;
      BWindow *motherWindow;
      BButton *okButton, *cancelButton;
      BMenu *yes;
      BMessage *info;
      

      BString *path;
      BList *refs;
      int32 myID;
};

#endif