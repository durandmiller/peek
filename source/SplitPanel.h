#ifndef SPLIT_PANEL_H
#define SPLIT_PANEL_H

#include <View.h>
#include <Region.h>

#define SPLIT_VERTICAL true
#define SPLIT_HORIZONTAL false


class SplitPanel : public BView{
   public:
    SplitPanel(BRect, char*, BView*, BView*,BRect, bool);
    
   private:
    virtual void MouseMoved( BPoint, uint32, const BMessage* );
    virtual void MouseDown(BPoint);
    virtual void MouseUp(BPoint);
    virtual void FrameResized(float , float);
//    virtual void Draw(BRect);

    bool way, reshaping;
    BPoint mousePoint;
    BRegion HotSpot;
    BView *alpha, *omega;   
};

#endif