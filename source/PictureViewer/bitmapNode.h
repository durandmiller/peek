#ifndef BITMAP_NODE_H
#define BITMAP_NODE_H


#include <Bitmap.h>
#include <Entry.h>
#include <TranslationUtils.h>
#include <View.h>
#include <Mime.h>
#include "Setup.h"
#include <TranslatorRoster.h>
#include <DataIO.h>
#include <BitmapStream.h>

class bitmapNode : public BView {

  public:
     bitmapNode(BRect, entry_ref*, Setup*);
    ~bitmapNode();

    BBitmap*  Pic();
    void GetRef( entry_ref *r );
    BEntry* GetEntry();

    // user control stuff
    bool Selected();
    void SetSelected(bool);
   
  private:
    virtual void Draw(BRect);
    virtual void MessageReceived(BMessage*);
    virtual void MouseUp(BPoint);
    virtual void MouseDown(BPoint);
    virtual void MouseMoved( BPoint, uint32, const BMessage* );    

    // drag & drop stuff
      void HandleTrashTarget(BMessage*);
      void HandleCopyTarget(BMessage*);
      void GetTranslatorInfo(const char *, translator_id *, uint32 *);
      bool SupportedFormat(const char *);


    BBitmap *pic;
    entry_ref *ref;
    bool selected;
    bool mouseDown;
    BPoint oldMousePos;
    Setup *setup;
};


#endif
