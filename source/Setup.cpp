#include "Setup.h"
#include "constants.h"

// copies & sets the default language filename into/from target.
void Setup::DefaultLanguage(char* target) { strcpy(target,defaultLanguage); }
void Setup::SetDefaultLanguage(char* target) { strcpy(defaultLanguage,target); }

// copies & sets Peek's current directory into/from target.
void Setup::RunningPath(char* target) { strcpy(target,runningPath); }
void Setup::SetRunningPath(char* target) { strcpy(runningPath,target); }

// copies & sets Peek's current directory into/from target.
void Setup::CurrentPath(char* target) { strcpy(target,currentPath); }
void Setup::SetCurrentPath(const char* target) { strcpy(currentPath,target); }


// copies & sets Peek's version into/from target.
void Setup::Version(char* target) { strcpy(target,version); }
void Setup::SetVersion(char* target) { strcpy(version,target); }

// follow file
bool Setup::FollowFile() { return followFile; }
void Setup::SetFollowFile(bool a) { followFile = a; }

// follow file
bool Setup::FullScreen() { return fullScreen; }
void Setup::SetFullScreen(bool a) { fullScreen = a; }

// follow file
bool Setup::RememberPath() { return rememberPath; }
void Setup::SetRememberPath(bool a) { rememberPath = a; }

// sliding
bool Setup::Sliding() { return sliding; }
void Setup::SetSliding(bool a) { sliding = a; }

// sliding delay
unsigned long Setup::SlideshowDelay() { return slideshowDelay; }
void Setup::SetSlideshowDelay(unsigned long a ) { slideshowDelay = a; }


// run non-image files
bool Setup::RunNonImageFiles() { return runNonImageFiles; }
void Setup::SetRunNonImageFiles(bool a) { runNonImageFiles = a; }


// images only
bool Setup::ImagesOnly() { return imagesOnly; }
void Setup::SetImagesOnly(bool a) { imagesOnly = a; }

// center load
bool Setup::LoadIntoCenter() { return centerLoad; }
void Setup::SetLoadIntoCenter(bool a) { centerLoad = a; }


// window Frame
BRect Setup::WindowFrame() { return windowFrame;}
void  Setup::SetWindowFrame(BRect R) { windowFrame = R;}

// file Frame
float Setup::FileListRight() { return fileListRight;}
void  Setup::SetFileListRight(float R) { fileListRight = R;}

// viewing Mode
int32 Setup::ViewingMode() { return viewingMode;}
void  Setup::SetViewingMode(int32 n) { viewingMode = n;}

// slideshow
int32 Setup::SlideshowMode() { return slideshowMode;}
void  Setup::SetSlideshowMode(int32 n) { slideshowMode = n;}

// thumbnail Mode
bool Setup::DragMode() { return dragMode;}
void  Setup::SetDragMode(bool a) { dragMode = a;}

// thumbnail Mode
bool Setup::CompactMode() { return compactMode;}
void  Setup::SetCompactMode(bool a) { compactMode = a;}

// thumbnail Mode
bool Setup::ThumbnailMode() { return thumbnailMode;}
void  Setup::SetThumbnailMode(bool a) { thumbnailMode = a;}

// thumbnail Mode
int Setup::ThumbSize() { return thumbSize;}
void  Setup::SetThumbSize(int n) { thumbSize = n;}

// negotiation Message
BMessage* Setup::NegotiationMessage() { return negotiationMessage;}
void  Setup::SetNegotiationMessage(BMessage* n) { negotiationMessage = n;}

// mouse mapping
long Setup::RightMouseAction() { return rightMouseAction; }
long Setup::MiddleMouseAction() { return middleMouseAction; }
long Setup::LeftMouseAction() { return leftMouseAction; }
long Setup::WheelMouseAction() { return wheelMouseAction; }

void Setup::SetRightMouseAction(long a) { rightMouseAction = a; }
void Setup::SetMiddleMouseAction(long a) { middleMouseAction = a; }
void Setup::SetLeftMouseAction(long a) { leftMouseAction = a; }
void Setup::SetWheelMouseAction(long a) { wheelMouseAction = a; }

// dragging
long Setup::DragAction() { return dragAction; }
void Setup::SetDragAction(long a) { dragAction = a; }



