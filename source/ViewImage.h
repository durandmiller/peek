#ifndef VIEW_IMAGE_H
#define VIEW_IMAGE_H

#include <View.h>
#include <Bitmap.h>
#include <Entry.h>
#include <TranslationUtils.h>
#include <ScrollBar.h>
#include <ScrollView.h>
#include <TranslatorRoster.h>
#include <Message.h>
#include "Region.h"
#include "Setup.h"
#include "Language.h"
#include "constants.h"
#include <Screen.h>
#include <BitmapStream.h>
#include <Mime.h>
#include <Directory.h>
#include <TranslationUtils.h>
#include <translation/TranslatorRoster.h>
#include <NodeInfo.h>

class ViewImage: public BView {
    public:
      ViewImage(BRect,char*,Setup*, Language*);
      ~ViewImage();
      void Clear();
      int32 LoadImage(BEntry *);
      BEntry* GetEntry();
      int32 LoadImage(BBitmap *);
      void Refresh();
      void ResizeToImage();
      void CreateThumbImage(char *);
      float Width();
      float Height();
      BBitmap *getClipping();
     
    private:
      void GetTranslatorInfo(const char *m, translator_id *t, uint32 *t2);
      virtual void MessageReceived(BMessage *);
      virtual void Draw(BRect);
      virtual void FrameResized(float,float);
      bool SupportedFormat(const char *);

      void HandleSimpleData(BMessage *);
      void HandleMimeData(BMessage *);
      void HandleTrashTarget(BMessage *);
      void HandleCopyTarget(BMessage *);


      void AdjustScrollBars();

      BBitmap *image;
      BEntry *file;  
      BView *picView,*picInfo;
      Setup* setup;
      Language* words;
};

#endif