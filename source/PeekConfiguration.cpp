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

#include "PeekConfiguration.h"


void PeekConfiguration::SetVersion(char ver[10]) {
 strcpy(version,ver);
}

void PeekConfiguration::GetVersion(char *ver) {
 strcpy(ver,version);
}


void PeekConfiguration::SetSlideshowDelay(bigtime_t p) { slideshowDelay = p; }
void PeekConfiguration::SetViewMode(int m) { viewMode = m; }
int PeekConfiguration::ViewMode() { return viewMode; }

void PeekConfiguration::SetRunFile(bool m) { runFile = m;}
bool PeekConfiguration::RunFile() { return runFile;  }

void PeekConfiguration::SetDeleteAll(bool m) { deleteAll = m;}
bool PeekConfiguration::DeleteAll() { return deleteAll;  }

void PeekConfiguration::SetChangeOnDesktopLoad(bool m) { changeOnDesktopLoad = m;}
bool PeekConfiguration::ChangeOnDesktopLoad() { return changeOnDesktopLoad;  }

BRect PeekConfiguration::Frame() { return frame; }

void PeekConfiguration::SetChangeDirectory(bool a) {  changeDirectory = a;}
bool PeekConfiguration::ChangeDirectory() {  return changeDirectory;}

void PeekConfiguration::SetBackgroundFile(char* backg) {  strcpy(backgroundFile,backg); }
void PeekConfiguration::SetBackground(int32 a) {  background = a;}
int32 PeekConfiguration::Background()    {  return background; }
char* PeekConfiguration::BackgroundFile() {  return backgroundFile;}


void PeekConfiguration::SetOpenCompact(bool a) {  openCompact = a;}
bool PeekConfiguration::OpenCompact() {  return openCompact;}

void PeekConfiguration::SetFileListHide(bool a) { fileListHide = a; }
bool PeekConfiguration::FileListHide() { return fileListHide; }

void PeekConfiguration::SetFileListRight(int32 a) { fileListRight = a; }
int32 PeekConfiguration::FileListRight() { return fileListRight; }

void PeekConfiguration::SetFileDrop(bool a) { fileDrop = a; }
bool PeekConfiguration::FileDrop() {  return fileDrop;}

void PeekConfiguration::SetFrame(BRect k) { frame = k; }

void PeekConfiguration::SetDragMode(drawing_mode m) { dragMode = m;  }
drawing_mode PeekConfiguration::DragMode() { return dragMode;  }

bigtime_t PeekConfiguration::SlideshowDelay() { return slideshowDelay;  }
void PeekConfiguration::SetSlideshowMode(int a) { slideshowMode = a;  }

int PeekConfiguration::SlideshowMode() { return slideshowMode;  }

void PeekConfiguration::SetFullScreen(bool a) { fullScreen = a; }
bool PeekConfiguration::FullScreen() { return fullScreen; }

void PeekConfiguration::SetLeftButton(uint32 a) { leftMouse = a;}
void PeekConfiguration::SetRightButton(uint32 a) { rightMouse = a;}
void PeekConfiguration::SetMiddleButton(uint32 a) { middleMouse = a;}

uint32 PeekConfiguration::LeftButton() { return leftMouse;}
uint32 PeekConfiguration::RightButton() { return rightMouse;}
uint32 PeekConfiguration::MiddleButton() { return middleMouse;}