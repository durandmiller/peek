#ifndef VIEW_FILE_DIR_H
#define VIEW_FILE_DIR_H

#include <OutlineListView.h>
#include "PListItem.h"
#include <Path.h>
#include "LanguageConstants.h"
#include "Setup.h"
#include "Language.h"


class ViewFileDir : public BOutlineListView {
  public:
    ViewFileDir( BRect, char*, Setup*, Language*);
    virtual void MessageReceived(BMessage *);
  private:
    Setup *setup;
    Language *words;
    virtual bool InitiateDrag(BPoint, int32, bool);
};


#endif