#ifndef CONSTANTS_H
#define CONSTANTS_H

#define PeekVersion "Peek 0.6"

#define PEEK_DOCUMENTATION					'html'
#define PEEK_DIR_INVOKED					'DIRI'
#define PEEK_FILE_INVOKED					'FILI'
#define PEEK_FILE_SELECTED					'HEYO'
#define PEEK_DELETE_FILE					'DELE'

// slideshow modes	

#define PEEK_SLIDESHOW_ASCENDING			'PSSA'
#define PEEK_SLIDESHOW_DESCENDING			'PSSD'
#define PEEK_SLIDESHOW_RANDOM				'PSSR'

// viewing types
#define PEEK_IMAGE_TILE						0
#define PEEK_IMAGE_SCALE_TO_WINDOW			1
#define PEEK_IMAGE_WINDOW_TO_IMAGE			3
#define PEEK_IMAGE_NORMAL					4
#define PEEK_IMAGE_THUMBNAILS				5

// constants for BMessage menu stuff
#define PEEK_TRIGGER_IMAGE_TILE				'PTIT'
#define PEEK_TRIGGER_IMAGE_SCALE			'PTIS'
#define PEEK_TRIGGER_IMAGE_WINDOW			'PTIW'
#define PEEK_TRIGGER_IMAGE_NORMAL			'PTIN'
#define PEEK_TRIGGER_IMAGE_THUMBNAILS		'PTHU'

#define PEEK_SCREEN_CAPTURE_WITHOUT			'PSCO'
#define PEEK_SCREEN_CAPTURE_WITH			'PSCW'

#define PEEK_TOGGLE_FULL_SCREEN				'TGFS'
#define PEEK_TOGGLE_FILE_LIST				'TGFL'
#define PEEK_TOGGLE_SLIDE_SHOW				'TGSS'
#define PEEK_TOGGLE_IMAGES_ONLY				'PTIO'

// desktop settings
#define PEEK_LOAD_DESKTOP					'PLDS'

#define PEEK_DESKTOP_TILE_ALL				'PDTA'
#define PEEK_DESKTOP_CENTER_ALL				'PDCA'
#define PEEK_DESKTOP_SCALE_ALL				'PDSA'
#define PEEK_DESKTOP_MANUAL_ALL				'PDMA'

#define PEEK_DESKTOP_TILE_ONE				'PDTO'
#define PEEK_DESKTOP_CENTER_ONE				'PDCO'
#define PEEK_DESKTOP_SCALE_ONE				'PDSO'
#define PEEK_DESKTOP_MANUAL_ONE				'PDMO'

#define PEEK_LANGUAGE_CHANGE				'LANG'
#define PEEK_SLIDESHOW_DELAY				'PSLD'
#define PEEK_MOUSE_CHANGE					'PMCC'

// mouse mappings

#define P_SCROLLING							'P_SC'
#define P_DRAGGING							'P_DR'
#define P_CLIPPING							'P_CL'
#define P_POPUPMENU							'P_PO'
#define P_OPENNEW							'P_OP'
#define P_FULLSCREEN						'P_FS'
#define P_HIDEFILES 						'P_HF'

#define PEEK_DRAG_MODE						'PDRA'
#define PEEK_DRAG_SWITCH					'PDSW'

#define PEEK_MAKE_DEFAULT					'defa'
#define PEEK_SAVE_OPTIONS					'psav'
#define PEEK_EXEC_NON						'PEXE'
#define PEEK_LOAD_INTO_CENTER				'PLIC'

#define PEEK_THUMB_CHANGE					'PTTH'

#endif