#include <efi.h>

#define MARGIN 50

#define BACKGROUND_COLOR 0x0003bb85

typedef struct
{
	UINT32 width;
	UINT32 height;
	UINT32 ppsl;
	UINT32 *fb;
} Screen;

typedef struct
{
	UINT32 width;
	UINT32 height;
	UINT8 *Cells;
} Board;

int createBoard(EFI_SYSTEM_TABLE *SystemTable, Board *board)
{
	EFI_ALLOCATE_TYPE type = EfiLoaderData;
	UINTN size = board->width * board->height;
	EFI_STATUS status = SystemTable->BootServices->AllocatePool(type, size, (void **)board->Cells);
	if EFI_ERROR (status)
		return 1;

	for (int i = 0; i < board->width * board->height; i++)
	{
		board->Cells[i] = 0x0;
	}
	return 0;
}
int updateBoard(Board *board)
{
	UINT8 rowfullness = 0;
	UINT8 floating=0;
	UINT32 index,index_below;
	for (int i = board->height - 1; i >= 0; i--)
	{
		rowfullness = floating = 0;
		for (int j = board->width; j >= 0; j--)
		{
			index=j+i*board->width;
			index_below=j+(i+1)*board->width;
			// Check if cell is populated
			if (board->Cells[index])
			{
				rowfullness++;
				// Check floating piece
				if (!board->Cells[index_below] && i<board->height-1)
				{
					board->Cells[index_below] = board->Cells[index];
					board->Cells[index] = 0x0;
					floating=1;
				}
				
			}
			
		}
		// Check Full Row
		if (rowfullness > board->width && !floating)
		{
			for (int k = index; k < index + board->width; k++)
			{
				board->Cells[k] = 0x0;
			}
		}
	}
}
int drawScreen(Screen *screen, Board *board)
{

	UINT32 cell_size;

	if (screen->width <= screen->height)
		cell_size = (screen->width - 2 * MARGIN) / board->width;
	else
		cell_size = (screen->height - 2 * MARGIN) / board->height;

	// Draw Background

	// for(int y=0;y<screen->height;y++){
	// 	for(int x=0;x<screen->width;x++){
	// 		screen->fb[x+y*screen->ppsl]=BACKGROUND_COLOR;
	// 	}
	// }

	// Draw Board
	UINT32 x1, y1, x2, y2;
	UINT8 r,g,b;

	UINT32 color;

	for (int i = 0; i < board->width * board->height; i++)
	{
		x1 = (screen->width - board->width * cell_size) / 2 + (i % board->width) * cell_size;
		y1 = (screen->height - board->height * cell_size) / 2 + (i / board->width) * cell_size;

		x2 = x1 + cell_size;
		y2 = y1 + cell_size;

		r=(board->Cells[i]>>4&0b11)*0xff;
		g=(board->Cells[i]>>2&0b11)*0xff;
		b=(board->Cells[i]   &0b11)*0xff;

		color=r<<16 | g<<8 | b;

		for (int y = y1; y < y2; y++)
		{
			for (int x = x1; x < x2; x++)
			{
				screen->fb[x + y * screen->ppsl] = color;
			}
		}
	}

	return 0;
};

EFI_STATUS EFIAPI efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{

	SystemTable->ConOut->ClearScreen(SystemTable->ConOut);

	// Initializing GOP
	EFI_GUID GOP_GUID = EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;

	EFI_GRAPHICS_OUTPUT_PROTOCOL *GOP = NULL;

	EFI_STATUS status;

	status = SystemTable->BootServices->LocateProtocol(&GOP_GUID, (void *)NULL, (void **)&GOP);
	if (status != EFI_SUCCESS)
		SystemTable->ConOut->OutputString(SystemTable->ConOut, L"[ ERROR ] Graphics Output Protocol Not Found!");

	GOP->SetMode(GOP, 0);

	UINT32 *fb = (UINT32 *)GOP->Mode->FrameBufferBase;

	UINT8 FPS=10;

	Screen screen;

	screen.width = GOP->Mode->Info->HorizontalResolution;
	screen.height = GOP->Mode->Info->VerticalResolution;
	screen.ppsl = GOP->Mode->Info->PixelsPerScanLine;
	screen.fb = fb;

	// Initialize Timer

	// Initialize Board
	Board board;

	board.width = 10;
	board.height = 20;

	createBoard(SystemTable, &board);

	EFI_INPUT_KEY key;

	while (1)
	{
		updateBoard(&board);
		drawScreen(&screen, &board);

		status = SystemTable->ConIn->ReadKeyStroke(SystemTable->ConIn, &key);

		if (status == EFI_SUCCESS)
		{
			switch (key.UnicodeChar)
			{
			case L'1':
				board.Cells[0] = 0b01111111;
				break;
			case L'2':
				board.Cells[1] = 0b01111111;
				break;
			case L'3':
				board.Cells[2] = 0b01111111;
				break;
			case L'4':
				board.Cells[3] = 0b01111111;
				break;
			case L'5':
				board.Cells[4] = 0b01111111;
				break;
			case L'6':
				board.Cells[5] = 0b01111111;
				break;
			case L'7':
				board.Cells[6] = 0b01111111;
				break;
			case L'8':
				board.Cells[7] = 0b01111111;
				break;
			case L'9':
				board.Cells[8] = 0b01111111;
				break;
			case L'0':
				board.Cells[9] = 0b01111111;
				break;
			default:
				if(key.ScanCode == SCAN_UP) FPS++;
				else if(key.ScanCode == SCAN_DOWN)FPS--;
				break;
			}
		}

		SystemTable->BootServices->Stall(1000000 / FPS);
	}

	return EFI_SUCCESS;
}
