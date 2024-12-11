#ifndef STYLE_H
#define STYLE_H

/**
 * Kid: "Mom, can we have Tailwind?"
 * Mom: "No, we have Tailwind at home."
 * Tailwind at home: style.h
 *
 * @warning Requires ANSI-compatible terminal support
 *
 * @author y4nked/kiwz
 * @notes This code doesn't include the full capabilities of ANSI escapes,
 * please feel free to add it by your self rom this source
 * https://gist.github.com/fnky/458719343aabd01cfb17a3a4f7296797 or any other
 * sources.
 *
 * Example usage:
 * #include "style.h"   // Adjust your path
 * // Basic text coloring
 * printf(BLUE "This text is blue\n" RESET);
 *
 * // Combining styles
 * printf(BOLD RED "Bold red text" BLUE "this is bold blue\n" RESET);
 *
 * // Background and text color
 * printf(BG_GREEN BLACK "Green background with black text" RESET "\n");
 *
 * // Cursor manipulation
 * printf(HIDE_CURSOR);  // Hide the cursor
 * // ... do something ...
 * printf(SHOW_CURSOR);  // Show the cursor again
 *
 * // Terminal effects
 * printf(CLEAR_SCREEN);  // Clear the screen
 * printf(SOUND);         // Trigger a beep
 */

// Terminal effects
#define CLEAR_SCREEN "\033c" // Only clear the shown screen (not really)
#define SOUND "\a"

// Cursor manipulation
#define HIDE_CURSOR "\033[?25l"
#define SHOW_CURSOR "\033[?25h"
#define BLOCK_CURSOR "\033[2 q"            // Blinking block
#define STEADY_BLOCK_CURSOR "\033[0 q"     // Steady block
#define UNDERLINE_CURSOR "\033[4 q"        // Blinking underline
#define STEADY_UNDERLINE_CURSOR "\033[3 q" // Steady underline
#define BAR_CURSOR "\033[6 q"              // Blinking bar
#define STEADY_BAR_CURSOR "\033[5 q"       // Steady bar

// Text formatting
#define DIM "\033[2m"           // Dim text
#define ITALIC "\033[3m"        // Italic text
#define UNDERLINE "\033[4m"     // Underline text
#define BLINK "\033[5m"         // Blink text (COOL)
#define REVERSE "\033[7m"       // Reverse colors
#define HIDDEN "\033[8m"        // Hidden text
#define STRIKETHROUGH "\033[9m" // Strikethrough text

// Text colors
#define RED   "\x1B[31m"
#define GRN   "\x1B[32m"
#define YEL   "\x1B[33m"
#define BLU   "\x1B[34m"
#define MAG   "\x1B[35m"
#define CYN   "\x1B[36m"
#define WHT   "\x1B[37m"
#define BOLD  "\x1B[1m"
#define RESET "\x1B[0m"

// Bright text colors
#define BRIGHT_BLACK "\033[90m"
#define BRIGHT_RED "\033[91m"
#define BRIGHT_GREEN "\033[92m"
#define BRIGHT_YELLOW "\033[93m"
#define BRIGHT_BLUE "\033[94m"
#define BRIGHT_MAGENTA "\033[95m"
#define BRIGHT_CYAN "\033[96m"
#define BRIGHT_WHITE "\033[97m"

// Background colors
#define BG_BLACK "\033[40m"
#define BG_RED "\033[41m"
#define BG_GREEN "\033[42m"
#define BG_YELLOW "\033[43m"
#define BG_BLUE "\033[44m"
#define BG_MAGENTA "\033[45m"
#define BG_CYAN "\033[46m"
#define BG_WHITE "\033[47m"

// Bright background colors
#define BG_BRIGHT_BLACK "\033[100m"
#define BG_BRIGHT_RED "\033[101m"
#define BG_BRIGHT_GREEN "\033[102m"
#define BG_BRIGHT_YELLOW "\033[103m"
#define BG_BRIGHT_BLUE "\033[104m"
#define BG_BRIGHT_MAGENTA "\033[105m"
#define BG_BRIGHT_CYAN "\033[106m"
#define BG_BRIGHT_WHITE "\033[107m"

#endif // STYLE_H
