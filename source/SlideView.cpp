//    Peek, An Image Viewing Program for BeOS
//    Copyright (C) 2000 Durand Miller
//
//    This program is free software; you can redistribute it and/or modify
//    it under the terms of the GNU General Public License as published by
//    the Free Software Foundation, version 2.
//
//    This program is distributed in the hope that it will be useful,
//    but WITHOUT ANY WARRANTY; without even the implied warranty of
//    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//    GNU General Public License for more details.
//
//    You should have received a copy of the GNU General Public License
//    along with this program; if not, write to the Free Software
//    Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
//

#include "SlideView.h"

SlideView::SlideView(BRect R, char *name) 
: BView(R, name, B_FOLLOW_ALL_SIDES,B_FRAME_EVENTS)
{
 mouseDown = false;
}

void SlideView::SetRegion(BRegion T) 
{
 hotRegion = T;
}


void SlideView::MouseDown( BPoint a) {
  if (hotRegion.Contains(a)) {
      mouseDown = true;
      SetMouseEventMask(1);
      downSpot = ConvertToScreen(a);
  }    
}

#include "PeekWindow.h"

void SlideView::MouseMoved( BPoint a, uint32 k, const BMessage* ) {
  if (mouseDown) {
    BPoint temp = ConvertToScreen(a);
    BRect tempR = hotRegion.RectAt(0);
    float difference = temp.x - downSpot.x;

    if ((tempR.left < B_V_SCROLL_BAR_WIDTH + 10) && difference < 0) return;
    if ((tempR.right > Bounds().right - B_V_SCROLL_BAR_WIDTH - 10) && difference > 0) return;

    ((PeekWindow*)Window())->SliderMoved(difference);  

    hotRegion.MakeEmpty();
    tempR.left += difference;
    tempR.right += difference;
    hotRegion.Set(tempR);
    downSpot = temp;
  }
}

void SlideView::MouseUp( BPoint a) {
 if (mouseDown) {
   mouseDown = false;
   SetMouseEventMask(0);
 }  
}


void SlideView::FrameResized( float a, float b) {
 BRect tempR = hotRegion.RectAt(0);
 tempR.bottom = Bounds().bottom - 10;
 hotRegion.Set(tempR);
}