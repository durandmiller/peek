#ifndef _SLIDE_VIEW_H_
#define _SLIDE_VIEW_H_

// SlideView is going to be the BView that we add two different views to,
// specify the hot region and then it will call SliderMoved in the parent
// window whenever the hot region is dragged.
// It could also change the cursor to show that the hot region is movable.
// I should extend it to cope with different directional drags...!

#include <View.h>
#include <Message.h>
#include <Region.h>

class SlideView : public BView {
  public:
   SlideView(BRect, char*);
   void SetRegion(BRegion);
   
  private:
   virtual void FrameResized(float, float);
   bool mouseDown;
   BPoint downSpot;
   virtual void MouseDown( BPoint );
   virtual void MouseMoved( BPoint, uint32, const BMessage* );
   virtual void MouseUp( BPoint );
   BRegion hotRegion;
};


#endif