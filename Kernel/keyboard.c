// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <keyboard.h>
#include <process.h>
#include <scheduler.h>
#include <terminal.h>

static volatile char keyboardBuffer[BUFFER_SIZE];
static volatile uint64_t readIndex = 0;
static volatile uint64_t writeIndex = 0;

static int shift_pressed = 0;
static int ctrl_pressed = 0;

static volatile uint8_t pendingInterrupt = 0;

const char scan_code_to_ascii_table[128] = {/* SCAN: 0x00 */ 0,
											/* SCAN: 0x01 */ 27, // ESC
											/* SCAN: 0x02 */ '1',
											/* SCAN: 0x03 */ '2',
											/* SCAN: 0x04 */ '3',
											/* SCAN: 0x05 */ '4',
											/* SCAN: 0x06 */ '5',
											/* SCAN: 0x07 */ '6',
											/* SCAN: 0x08 */ '7',
											/* SCAN: 0x09 */ '8',
											/* SCAN: 0x0A */ '9',
											/* SCAN: 0x0B */ '0',
											/* SCAN: 0x0C */ '-',
											/* SCAN: 0x0D */ '=',
											/* SCAN: 0x0E */ '\b',
											/* SCAN: 0x0F */ '\t',
											/* SCAN: 0x10 */ 'q',
											/* SCAN: 0x11 */ 'w',
											/* SCAN: 0x12 */ 'e',
											/* SCAN: 0x13 */ 'r',
											/* SCAN: 0x14 */ 't',
											/* SCAN: 0x15 */ 'y',
											/* SCAN: 0x16 */ 'u',
											/* SCAN: 0x17 */ 'i',
											/* SCAN: 0x18 */ 'o',
											/* SCAN: 0x19 */ 'p',
											/* SCAN: 0x1A */ '[',
											/* SCAN: 0x1B */ ']',
											/* SCAN: 0x1C */ '\n',
											/* SCAN: 0x1D */ 0, // CTRL
											/* SCAN: 0x1E */ 'a',
											/* SCAN: 0x1F */ 's',
											/* SCAN: 0x20 */ 'd',
											/* SCAN: 0x21 */ 'f',
											/* SCAN: 0x22 */ 'g',
											/* SCAN: 0x23 */ 'h',
											/* SCAN: 0x24 */ 'j',
											/* SCAN: 0x25 */ 'k',
											/* SCAN: 0x26 */ 'l',
											/* SCAN: 0x27 */ ';',
											/* SCAN: 0x28 */ '\'',
											/* SCAN: 0x29 */ '|',
											/* SCAN: 0x2A */ 0, // LEFT SHIFT
											/* SCAN: 0x2B */ '\\',
											/* SCAN: 0x2C */ 'z',
											/* SCAN: 0x2D */ 'x',
											/* SCAN: 0x2E */ 'c',
											/* SCAN: 0x2F */ 'v',
											/* SCAN: 0x30 */ 'b',
											/* SCAN: 0x31 */ 'n',
											/* SCAN: 0x32 */ 'm',
											/* SCAN: 0x33 */ ',',
											/* SCAN: 0x34 */ '.',
											/* SCAN: 0x35 */ '/',
											/* SCAN: 0x36 */ 0, // RIGHT SHIFT
											/* SCAN: 0x37 */ '*',
											/* SCAN: 0x38 */ 0, // ALT
											/* SCAN: 0x39 */ ' ',
											/* SCAN: 0x3A */ 0,	  // CAPS LOCK
											/* SCAN: 0x3B */ 0,	  // F1
											/* SCAN: 0x3C */ 0,	  // F2
											/* SCAN: 0x3D */ 0,	  // F3
											/* SCAN: 0x3E */ 0,	  // F4
											/* SCAN: 0x3F */ 0,	  // F5
											/* SCAN: 0x40 */ 0,	  // F6
											/* SCAN: 0x41 */ 0,	  // F7
											/* SCAN: 0x42 */ 0,	  // F8
											/* SCAN: 0x43 */ 0,	  // F9
											/* SCAN: 0x44 */ 0,	  // F10
											/* SCAN: 0x45 */ 0,	  // NUM LOCK
											/* SCAN: 0x46 */ 0,	  // SCROLL LOCK
											/* SCAN: 0x47 */ '7', // KEYPAD 7
											/* SCAN: 0x48 */ '8', // KEYPAD 8
											/* SCAN: 0x49 */ '9', // KEYPAD 9
											/* SCAN: 0x4A */ '-',
											/* SCAN: 0x4B */ '4', // KEYPAD 4
											/* SCAN: 0x4C */ '5', // KEYPAD 5
											/* SCAN: 0x4D */ '6', // KEYPAD 6
											/* SCAN: 0x4E */ '+',
											/* SCAN: 0x4F */ '1', // KEYPAD 1
											/* SCAN: 0x50 */ '2', // KEYPAD 2
											/* SCAN: 0x51 */ '3', // KEYPAD 3
											/* SCAN: 0x52 */ '0', // KEYPAD 0
											/* SCAN: 0x53 */ '.',
											/* SCAN: 0x54 */ 0,
											/* SCAN: 0x55 */ 0,
											/* SCAN: 0x56 */ 0,
											/* SCAN: 0x57 */ 0, // F11
											/* SCAN: 0x58 */ 0, // F12
											/* SCAN: 0x59 */ 0,
											/* SCAN: 0x5A */ 0,
											/* SCAN: 0x5B */ 0,
											/* SCAN: 0x5C */ 0,
											/* SCAN: 0x5D */ 0,
											/* SCAN: 0x5E */ 0,
											/* SCAN: 0x5F */ 0,
											/* SCAN: 0x60 */ 0,
											/* SCAN: 0x61 */ 0,
											/* SCAN: 0x62 */ 0,
											/* SCAN: 0x63 */ 0,
											/* SCAN: 0x64 */ 0,
											/* SCAN: 0x65 */ 0,
											/* SCAN: 0x66 */ 0,
											/* SCAN: 0x67 */ 0,
											/* SCAN: 0x68 */ 0,
											/* SCAN: 0x69 */ 0,
											/* SCAN: 0x6A */ 0,
											/* SCAN: 0x6B */ 0,
											/* SCAN: 0x6C */ 0,
											/* SCAN: 0x6D */ 0,
											/* SCAN: 0x6E */ 0,
											/* SCAN: 0x6F */ 0,
											/* SCAN: 0x70 */ 0,
											/* SCAN: 0x71 */ 0,
											/* SCAN: 0x72 */ 0,
											/* SCAN: 0x73 */ 0,
											/* SCAN: 0x74 */ 0,
											/* SCAN: 0x75 */ 0,
											/* SCAN: 0x76 */ 0,
											/* SCAN: 0x77 */ 0,
											/* SCAN: 0x78 */ 0,
											/* SCAN: 0x79 */ 0,
											/* SCAN: 0x7A */ 0,
											/* SCAN: 0x7B */ 0,
											/* SCAN: 0x7C */ 0,
											/* SCAN: 0x7D */ 0,
											/* SCAN: 0x7E */ 0,
											/* SCAN: 0x7F */ 0};

const char scan_code_to_ascii_shift_table[128] = {
	0,	 27,  '!', '"', '#', '$', '%',	'&', '/', '(', ')', '=', '?', '?', '\b', '\t', 'Q', 'W', 'E', 'R', 'T', 'Y',
	'U', 'I', 'O', 'P', '{', '}', '\n', 0,	 'A', 'S', 'D', 'F', 'G', 'H', 'J',	 'K',  'L', ';', ']', '[', 0,	'}',
	'Z', 'X', 'C', 'V', 'B', 'N', 'M',	';', ':', '_', 0,	'*', 0,	  ' ', 0,	 0,	   0,	0,	 0,	  0,   0,	0,
	0,	 0,	  0,   0,	0,	 '7', '8',	'9', '-', '4', '5', '6', '+', '1', '2',	 '3',  '0', '.', 0,	  0,   0,	0,
	0,	 0,	  0,   0,	0,	 0,	  0,	0,	 0,	  0,   0,	0,	 0,	  0,   0,	 0,	   0,	0,	 0,	  0,   0,	0,
	0,	 0,	  0,   0,	0,	 0,	  0,	0,	 0,	  0,   0,	0,	 0,	  0,   0,	 0,	   0,	0};

// PID del proceso bloqueado leyendo en read
static pid_t waitingReader = NO_PID;

static void keyboardBufferPush(char c) {
	if (c == 0) {
		return;
	}

	uint64_t nextWriteIndex = (writeIndex + 1) % BUFFER_SIZE;

	if (nextWriteIndex == readIndex) {
		return; // buffer lleno
	}

	keyboardBuffer[writeIndex] = c;
	writeIndex = nextWriteIndex;

	PCB *reader = getProcess(waitingReader);
	if (reader != NULL && reader->state == BLOCKED) {
		waitingReader = NO_PID;
		reader->state = READY;
	}
}

static uint8_t keyboardHasData() {
	uint64_t read = readIndex;
	uint64_t write = writeIndex;
	return read != write;
}

static char keyboardReadChar() {
	if (!keyboardHasData()) {
		return 0;
	}

	char c = keyboardBuffer[readIndex];
	readIndex = (readIndex + 1) % BUFFER_SIZE;

	return c;
}

char keyboardRead(void) {
	PCB *self = getCurrentProcess();

	while (!keyboardHasData()) {
		waitingReader = self->pid;
		self->state = BLOCKED;
		yield();
	}

	waitingReader = NO_PID;
	return keyboardReadChar();
}

void keyboardRemoveReader(pid_t pid) {
	if (waitingReader == pid) {
		waitingReader = NO_PID;
	}
}

void keyboardHandler(void) {
	uint8_t scancode = inb(KEYBOARD_DATA_PORT);

	if (scancode & 0x80) {
		uint8_t releasedScancode = scancode & 0x7F;

		if (releasedScancode == LEFT_SHIFT_SCAN || releasedScancode == RIGHT_SHIFT_SCAN) {
			shift_pressed = 0;
		}

		if (releasedScancode == CTRL_SCAN) {
			ctrl_pressed = 0;
		}

		return;
	}

	if (scancode >= 128) {
		return;
	}

	if (scancode == LEFT_SHIFT_SCAN || scancode == RIGHT_SHIFT_SCAN) {
		shift_pressed = 1;
		return;
	}

	if (scancode == CTRL_SCAN) {
		ctrl_pressed = 1;
		return;
	}

	if (ctrl_pressed) {
		if (scancode == C_SCAN) {
			pendingInterrupt = 1;
		}
		else if (scancode == D_SCAN) {
			pid_t fg = getForegroundPid();
			if (fg != SHELL_PID && fg != NO_PID) {
				keyboardBufferPush(KEYBOARD_EOF_MARKER);
			}
		}
		return;
	}

	char asciiChar = 0;

	if (shift_pressed) {
		asciiChar = scan_code_to_ascii_shift_table[scancode];
	}
	else {
		asciiChar = scan_code_to_ascii_table[scancode];
	}

	keyboardBufferPush(asciiChar);
}

void keyboardHandlePendingKill(void) {
	if (!pendingInterrupt) {
		return;
	}

	pendingInterrupt = 0;

	if (!hasForegroundJob()) {
		return; // en el prompt ctrl+c no hace nada
	}
	terminalWrite("^C\n");
	killForegroundJob();
}