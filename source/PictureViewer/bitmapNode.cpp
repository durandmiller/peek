#include "bitmapNode.h"
#include "PeekApp.h"
#include <Roster.h>

// -----------------------------------------------------------
//   bitmapNode -- a little BView that will be a thumbnail object
//                 and tells the mommy view all that happens to
//                 it. 
// -----------------------------------------------------------


// Constructor ---
//
//             p is the Previous bitmapNode in the list
//             n is the next bitmapNode ...
//             d is the bitmap you're passing in. 
//               It is not deleted and you should NOT delete it when it's returned
//               It's mine now.


// IMPORTANT - do not delete the entry_ref or the BBitmap that you pass
//             in to the constructors.
//             The destructor destroys them.

bitmapNode::bitmapNode(BRect rect, entry_ref *r, Setup *s) 
 : BView( rect, "aBitmapNode", 0, B_WILL_DRAW )
{
 setup = s;
 ref = r;
 pic = BTranslationUtils::GetBitmap(ref);
 selected = false;
 SetViewColor(180,130,130);
}


bitmapNode::~bitmapNode() 
{
  delete ref;
  delete pic;
//  BView::~BView();
}

//  information stuff

BBitmap* bitmapNode::Pic() {  return pic; }
void bitmapNode::GetRef( entry_ref *r ) {   *r = *ref; }

// GetEntry -- returns a NEW BEntry! So you should delete it when
//             you're done with it. Returns NULL if the node
//             only has a picture in it.
BEntry* bitmapNode::GetEntry() { 
      return (new BEntry(ref, true)); 
}


// ----------------------------------------------------------------------
//                          User control stuff
// ----------------------------------------------------------------------

void bitmapNode::SetSelected(bool a) {
      selected = a;
      if (a)  SetDrawingMode( B_OP_BLEND );
         else SetDrawingMode( B_OP_COPY );
      Invalidate();       
}

bool bitmapNode::Selected() {
      return selected;
}


// ----------------------------------------------------------------------
//                             Drawing methods
// ----------------------------------------------------------------------

// Draw -- simply draws the image in the whole bounds, so far
//
void bitmapNode::Draw( BRect r ) {
   DrawBitmap( pic, Bounds() );
   Sync();
}


// ----------------------------------------------------------------------
//                            MOUSE HOOK FUNCTIONS
// ----------------------------------------------------------------------

#include "pictureViewer.h"

// MouseUp --  The purpose of MouseUp in this class is to tell the
//             owning BView that this particular image was selected
//
void bitmapNode::MouseUp( BPoint a ) {
    mouseDown = false;
    ((PictureViewer*)Parent())->Clicked(this);
  
}

void bitmapNode::MouseDown(BPoint a) {
  mouseDown = true;  
  oldMousePos = a;  

   uint32 buttons;
   int32 action = 0;
   BPoint ad;
   GetMouse(&ad, &buttons );
  
   if ( buttons == B_PRIMARY_MOUSE_BUTTON )  action = setup->LeftMouseAction();
   if ( buttons == B_SECONDARY_MOUSE_BUTTON )  action = setup->RightMouseAction();
   if ( buttons == B_TERTIARY_MOUSE_BUTTON )  action = setup->MiddleMouseAction();
  
  if (action == P_OPENNEW) {
       be_roster->Launch(ref);
       return;
  }
  
}


// MouseMoved -- Handles a lot of the important stuff
//               and user input.
void bitmapNode::MouseMoved(BPoint a, uint32 m, const BMessage* msg) {
   if (mouseDown == false) return;

   uint32 buttons;
   int32 action = 0;
   BPoint ad;
   GetMouse(&ad, &buttons );
  
   if ( buttons == B_PRIMARY_MOUSE_BUTTON )  action = setup->LeftMouseAction();
   if ( buttons == B_SECONDARY_MOUSE_BUTTON )  action = setup->RightMouseAction();
   if ( buttons == B_TERTIARY_MOUSE_BUTTON )  action = setup->MiddleMouseAction();
   
   if ( action == P_DRAGGING ) {
          BBitmap *dragImage;
          BMessage *msg;
          bool negotiated = setup->DragMode();
           
          // here comes the CTRL keyboard modifier
          if ( (modifiers() & B_CONTROL_KEY) == B_CONTROL_KEY ) negotiated = ! negotiated;
          //  and now it's finished.
       
          if (negotiated) {
            setup->SetNegotiationMessage(   ((PeekApp*)be_app)->SetupNegotiationMessage(setup->DragAction())      );
            msg = new BMessage (*setup->NegotiationMessage());
            BMimeType k("image");          
            dragImage = new BBitmap(BRect(0,0,31,31),B_CMAP8);
            msg->AddString("source","Peek");
            if (k.GetIcon(dragImage,B_LARGE_ICON) == B_OK) DragMessage(msg,dragImage, B_OP_ALPHA, BPoint(16,16));
            delete msg;
          } else {
             msg = new BMessage(B_SIMPLE_DATA);
             msg->AddRef("refs",ref);
      
             if (setup->DragAction() != 0) msg->AddInt32("be:actions",setup->DragAction() );
           
             BMimeType k("image");          
             dragImage = new BBitmap(BRect(0,0,31,31),B_CMAP8);
             msg->AddString("source","Peek");
             if (k.GetIcon(dragImage,B_LARGE_ICON) == B_OK) DragMessage(msg,dragImage, B_OP_ALPHA, BPoint(16,16));
            delete msg;
          }  
   }
   
}


// ------------------------------------------------------------------------------------
//                                    DRAG & DROP STUFF
//                         Mostly copied from the old bitmapNode.cpp file
// ------------------------------------------------------------------------------------


bool bitmapNode::SupportedFormat(const char *s) {
      translator_id *list;
      int32 num;
      BTranslatorRoster::Default()->GetAllTranslators(&list,&num);

       for (int i=0; i < num; i++) {
         int32 numOfTypes;
         const translation_format *in_types;
         BTranslatorRoster::Default()->GetInputFormats(list[i],&in_types,&numOfTypes);
         for (int j = 0; j <numOfTypes; j++) if ( strcmp(in_types[j].MIME,s) == 0) return true;
       }
 return false;
}



void bitmapNode::HandleCopyTarget(BMessage *e) {
  entry_ref targetRef;
  BBitmap *thePic = pic;

  // memory or file transfer ?
  if (e->FindRef("directory",&targetRef) == B_OK)  {

      BDirectory *targetDir = new BDirectory( &targetRef );
      if (targetDir->InitCheck() == B_OK) {
         BFile *targetFile = new BFile(targetDir,e->FindString("name"),B_WRITE_ONLY | B_CREATE_FILE | B_ERASE_FILE);
         if (targetFile->InitCheck() == B_OK) {

          BBitmap *dragImage = NULL;
          BBitmapStream *strm;
          strm = new BBitmapStream(thePic);    

          translator_id trans_id;
          uint32 type;

          GetTranslatorInfo(e->FindString("be:filetypes"),&trans_id,&type);
          BTranslatorRoster::Default()->Translate(trans_id,strm,NULL,targetFile,type);
          BNodeInfo *ni = new BNodeInfo(targetFile);
          ni->SetType(e->FindString("be:filetypes"));
          if (dragImage == NULL) strm->DetachBitmap(&thePic);
           else {
            strm->DetachBitmap(&dragImage);
            delete dragImage;
           }
          delete ni;
          delete strm;
         } 
        delete targetFile;
       }   
     delete targetDir;
     return;
   } 
   
  else {
     BMallocIO *data = new BMallocIO;
     BBitmapStream *imageSrc;
     imageSrc = new BBitmapStream(thePic);

     BMessage *package = new BMessage(B_MIME_DATA);
     translator_id trans_id;
     uint32 type;

     GetTranslatorInfo(e->FindString("be:types"),&trans_id,&type);
     if (BTranslatorRoster::Default()->Translate( trans_id, imageSrc, NULL, data, type ) != B_OK) return;
     package->AddData( e->FindString("be:types"),  B_MIME_DATA, data->Buffer(), data->BufferLength());
     e->SendReply(package);        

     imageSrc->DetachBitmap(&thePic);

     delete data;
     delete imageSrc;
     delete package;
  } 

}

void bitmapNode::GetTranslatorInfo(const char *m, translator_id *t, uint32 *t2) {
      translator_id *list;
      int32 num;
      BTranslatorRoster::Default()->GetAllTranslators(&list,&num);

       for (int i=0; i < num; i++) {
         int32 numOfTypes;
         const translation_format *out_types;
         BTranslatorRoster::Default()->GetOutputFormats(list[i],&out_types,&numOfTypes);
         for (int j = 0; j <numOfTypes; j++) if ( strcmp(out_types[j].MIME,m) == 0) {
           *t = list[i];
           *t2 = out_types[j].type;
           return;
         }
       }
 *t = 0;
 *t2 = 0;
}



void bitmapNode::HandleTrashTarget(BMessage *e) { }



// ------------------------------------------------------------------------------------
//                                   MessageReceived 
//                      Merely for the drag & drop abilities here
// ------------------------------------------------------------------------------------
void bitmapNode::MessageReceived(BMessage* e) {
   switch (e->what) {
     case B_TRASH_TARGET: HandleTrashTarget(e); break;                          
     case B_COPY_TARGET: HandleCopyTarget(e); break;                          
     default: BView::MessageReceived(e); break;
   }
}