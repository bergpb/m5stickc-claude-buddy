/*
Pets ported from github.com/anthropics/claude-desktop-buddy and redrawn for this project

Copyright 2026 Anthropic, PBC.

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

5x7 font: Adafruit GFX (glcdfont.c)

BSD 2-Clause License

Copyright (c) 2012 Adafruit Industries.  All rights reserved.  SPDX-License-Identifier: BSD-2-Clause

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

- Redistributions of source code must retain the above copyright notice,
  this list of conditions and the following disclaimer.
- Redistributions in binary form must reproduce the above copyright notice,
  this list of conditions and the following disclaimer in the documentation
  and/or other materials provided with the distribution.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
POSSIBILITY OF SUCH DAMAGE.
*/
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

struct BuddyState { const char *const (*frames)[5]; const uint8_t *seq; uint8_t len, div, adv; };
// state order: sleep, idle, busy, wait, party, heart
struct Buddy { const char *name; uint8_t r, g, b; BuddyState st[6]; };

static const char *const axolotl_0f[][5] = {
  {"            ", "            ", "}~(______)~{", "}~( -  - )~{", "  (_.--._)  "},
  {"            ", "            ", "~}(______){~", "~}( -  - ){~", "  (_.--._)  "},
};
static const uint8_t axolotl_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const axolotl_1f[][5] = {
  {"            ", "}~(______)~{", "}~( o  o )~{", "  (  __  )  ", "  (_/  \\_)  "},
  {"            ", "}~(______)~{", "}~( -  - )~{", "  (  __  )  ", "  (_/  \\_)  "},
  {"            ", "~}(______){~", "~}( o  o ){~", "  (  __  )  ", "  (_/  \\_)  "},
};
static const uint8_t axolotl_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const axolotl_2f[][5] = {
  {"            ", "}~(______)~{", "}~( v  v )~{", "  ( .--. )  ", "  (_/ \\_)   "},
  {"            ", "~}(______){~", "~}( v  v ){~", "  ( .--. )  ", "   (_/ \\_)  "},
  {"            ", "~}(______){~", "~}( v  v ){~", "  ( .... )  ", "  (_/  \\_)  "},
};
static const uint8_t axolotl_2s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const axolotl_3f[][5] = {
  {"}}        {{", "}}(______){{", "}}( O  O ){{", "  (  oo  )  ", "  (_/  \\_)  "},
  {"            ", "}~(______)~{", "}~( O  O )~{", "  (  oo  )  ", "  (_/  \\_)  "},
};
static const uint8_t axolotl_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const axolotl_4f[][5] = {
  {"}}        {{", "}}(______){{", "}}( ^  ^ ){{", "  ( \\__/ )  ", " /(_/  \\_)\\ "},
  {"            ", "~}(______){~", "~}( ^  ^ ){~", "  ( \\__/ )  ", "  (_/  \\_)  "},
};
static const uint8_t axolotl_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const axolotl_5f[][5] = {
  {"            ", "}~(______)~{", "}~( ^  ^ )~{", "  (  uu  )  ", "  (_/  \\_)  "},
  {"            ", "~}(______){~", "~}(#^  ^#){~", "  (  uu  )  ", "  (_/  \\_)  "},
};
static const uint8_t axolotl_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const blob_0f[][5] = {
  {"           ", "           ", " .-------. ", "(  - _ -  )", "`-._.-._.-'"},
  {"           ", "           ", " .-------. ", "(  - _ -  )", "`._.-._.-.'"},
};
static const uint8_t blob_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const blob_1f[][5] = {
  {"   .---.   ", "  ( o o )  ", " (   w   ) ", "(         )", "`-._.-._.-'"},
  {"   .---.   ", "  ( - - )  ", " (   w   ) ", "(         )", "`._.-._.-.'"},
  {"   .---.   ", "  ( o o )  ", " (   w   ) ", "(         )", "`._.-._.-.'"},
};
static const uint8_t blob_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const blob_2f[][5] = {
  {"   .---.   ", "  ( v v )  ", " (   -   ) ", "(         )", "`-._.-._.-'"},
  {"           ", "           ", " .-------. ", "(  v - v  )", "`._.-._.-.'"},
  {"   .---.   ", "   (v v)   ", "   ( . )   ", "  (     )  ", " (_.-._._) "},
};
static const uint8_t blob_2s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const blob_3f[][5] = {
  {"   .---.   ", "   (O O)   ", "   ( o )   ", "  (     )  ", " (_.-._._) "},
  {"   .---.   ", "  ( O O )  ", " (   o   ) ", "(         )", "`-._.-._.-'"},
};
static const uint8_t blob_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const blob_4f[][5] = {
  {"           ", "           ", " .-------. ", "(  ^ w ^  )", "`._.-._.-.'"},
  {"   .---.   ", "   (^ ^)   ", "   ( w )   ", "  (     )  ", " (_.-._._) "},
};
static const uint8_t blob_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const blob_5f[][5] = {
  {"   .---.   ", "  ( ^ ^ )  ", " (   u   ) ", "(         )", "`-._.-._.-'"},
  {"   .---.   ", "  ( ^ ^ )  ", " (   u   ) ", "(         )", "`._.-._.-.'"},
};
static const uint8_t blob_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const cactus_0f[][5] = {
  {"   .---.   ", "   |- -|   ", " n_| _ |_n ", "   |' '|   ", "  \\#####/  "},
  {"   .---.   ", "   |- -|   ", " n_| o |_n ", "   |' '|   ", "  \\#####/  "},
};
static const uint8_t cactus_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const cactus_1f[][5] = {
  {"   .-*-.   ", " n |o o| n ", " \\_| v |_/ ", "   |' '|   ", "  \\#####/  "},
  {"   .-*-.   ", " n |- -| n ", " \\_| v |_/ ", "   |' '|   ", "  \\#####/  "},
  {"   .-*-.   ", " n |o o|   ", " \\_| v |_n ", "   |' '|   ", "  \\#####/  "},
};
static const uint8_t cactus_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const cactus_2f[][5] = {
  {"   .-.-.   ", " n |v v|   ", " \\_| - |_n ", "   |' '|   ", "  \\#####/  "},
  {"   .-o-.   ", "   |v v| n ", " n_| - |_/ ", "   |' '|   ", "  \\#####/  "},
};
static const uint8_t cactus_2s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const cactus_3f[][5] = {
  {"   .-*-.   ", " n |O O| n ", " \\_| o |_/ ", "   |' '|   ", "  \\#####/  "},
  {"   .-!-.   ", "   |O O|   ", " n_| o |_n ", "   |' '|   ", "  \\#####/  "},
};
static const uint8_t cactus_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const cactus_4f[][5] = {
  {"   .{@}.   ", " n |^ ^|   ", " \\_| w |_n ", "   |' '|   ", "  \\#####/  "},
  {"   .{@}.   ", "   |^ ^| n ", " n_| w |_/ ", "   |' '|   ", "  \\#####/  "},
  {"   *{@}*   ", " n |^ ^| n ", " \\_| w |_/ ", "   |' '|   ", "  \\#####/  "},
};
static const uint8_t cactus_4s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const cactus_5f[][5] = {
  {"   .<3-.   ", " n |^ ^| n ", " \\_| u |_/ ", "   |' '|   ", "  \\#####/  "},
  {"   .-*-.   ", " n |^ ^| n ", " \\_| u |_/ ", "   |' '|   ", "  \\#####/  "},
};
static const uint8_t cactus_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const capybara_0f[][5] = {
  {"     @     ", "  n_____n  ", " ( _   _ ) ", "( .-----. )", "( | . . | )"},
  {"     @     ", "  n_____n  ", " ( _   _ ) ", "( .-----. )", "( | o o | )"},
};
static const uint8_t capybara_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const capybara_1f[][5] = {
  {"     @     ", "  n_____n  ", " ( -   - ) ", "( .-----. )", "( | o o | )"},
  {"     @     ", "  n_____n  ", " ( _   _ ) ", "( .-----. )", "( | o o | )"},
  {"     @     ", "  n_____n  ", " ( o   o ) ", "( .-----. )", "( | o o | )"},
};
static const uint8_t capybara_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const capybara_2f[][5] = {
  {"     @     ", "  n_____n  ", " ( -   - ) ", "( .-----. )", "( | o_o | )"},
  {"     @     ", "  n_____n  ", " ( -   - ) ", "( .-----. )", "( | o-o | )"},
  {"    @      ", "  n_____n  ", " ( -   - ) ", "( .-----. )", "( | o o | )"},
};
static const uint8_t capybara_2s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const capybara_3f[][5] = {
  {"     @     ", "  N_____N  ", " ( O   O ) ", "( .-----. )", "( | o o | )"},
  {"     @     ", "  n_____n  ", " ( O   O ) ", "( .-----. )", "( | oOo | )"},
};
static const uint8_t capybara_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const capybara_4f[][5] = {
  {"  *  @  *  ", "  n_____n  ", " ( ^   ^ ) ", "( .-----. )", "( | owo | )"},
  {" *   @   * ", "  n_____n  ", " ( ^   ^ ) ", "( .-----. )", "( | owo | )"},
};
static const uint8_t capybara_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const capybara_5f[][5] = {
  {"     @     ", "  n_____n  ", " ( ^   ^ ) ", "( .-----. )", "( | ouo | )"},
  {"  <3 @ <3  ", "  n_____n  ", " ( ^   ^ ) ", "( .-----. )", "( | ouo | )"},
};
static const uint8_t capybara_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const cat_0f[][5] = {
  {"           ", "           ", "  /\\_/\\__  ", " ( - - ) \\ ", " `-----'--)"},
  {"           ", "           ", "  /\\_/\\__  ", " ( _ _ ) \\ ", " `-----'--("},
};
static const uint8_t cat_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const cat_1f[][5] = {
  {"  /\\_/\\    ", " ( o o )   ", " (> w <)  )", " /     \\ / ", " (\") (\")_) "},
  {"  /\\_/\\    ", " ( - - )   ", " (> w <)  (", " /     \\ \\ ", " (\") (\")_) "},
  {"  /\\_/\\    ", " ( o o )   ", " (> w <)  (", " /     \\ \\ ", " (\") (\")_) "},
};
static const uint8_t cat_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const cat_2f[][5] = {
  {"  /\\_/\\    ", " ( v v )   ", " (> w <)  )", " /     \\ / ", " (\") (\")_) "},
  {"  /\\_/\\    ", " ( v v )   ", " (> w <)  (", " /     \\ \\ ", " (\") (\")_) "},
  {"  /\\_/\\    ", " ( v v )   ", " (> - <)  |", " /     \\ | ", " (\") (\")_) "},
};
static const uint8_t cat_2s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const cat_3f[][5] = {
  {"  /^_^\\    ", " ( O O )   ", " (> o <)  |", " /     \\ | ", " (\") (\")_) "},
  {"  /\\_/\\    ", " ( O O )   ", " (> o <)  )", " /     \\ / ", " (\") (\")_) "},
};
static const uint8_t cat_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const cat_4f[][5] = {
  {"  /\\_/\\    ", " ( ^ ^ )   ", " (> W <)  )", " /     \\ / ", " (\") (\")_) "},
  {"  /\\_/\\    ", " ( ^ ^ )   ", " (> W <)  (", " /     \\ \\ ", " (\") (\")_) "},
  {"  /\\_/\\    ", " ( * * )   ", " (> W <)  |", " /     \\ | ", " (\") (\")_) "},
};
static const uint8_t cat_4s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const cat_5f[][5] = {
  {"  /\\_/\\    ", " ( ^ ^ )   ", " (> u <)  )", " /     \\ / ", " (\") (\")_) "},
  {"  /\\_/\\    ", " ( ^ ^ )   ", " (> u <)  (", " /     \\ \\ ", " (\") (\")_) "},
};
static const uint8_t cat_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const chonk_0f[][5] = {
  {"           ", " /\\_____/\\ ", "( -     - )", "=    _    =", "(_________)"},
  {"           ", " /\\_____/\\ ", "( _     _ )", "=    _    =", "(_________)"},
};
static const uint8_t chonk_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const chonk_1f[][5] = {
  {" /\\_____/\\ ", "( o     o )", "=    w    =", "(         )", " (_)___(_) "},
  {" /\\_____/\\ ", "( -     - )", "=    w    =", "(         )", " (_)___(_) "},
  {" /\\_____/\\ ", "( o     o )", "=    w    =", "(   ...   )", " (_)___(_) "},
};
static const uint8_t chonk_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const chonk_2f[][5] = {
  {" /\\_____/\\ ", "( v     v )", "=    -    =", "(         )", "(_)____(_) "},
  {" /\\_____/\\ ", "( v     v )", "=    -    =", "(         )", " (_)____(_)"},
};
static const uint8_t chonk_2s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const chonk_3f[][5] = {
  {" /\\_____/\\ ", "( O     O )", "=    o    =", "(\\       /)", " (_)___(_) "},
  {" /\\_____/\\ ", "( O     O )", "=    o    =", "(         )", " (_)___(_) "},
};
static const uint8_t chonk_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const chonk_4f[][5] = {
  {" /\\_____/\\ ", "( ^     ^ )", "=    W    =", "(         )", "(_)_____(_)"},
  {" /\\_____/\\ ", "( ^     ^ )", "=    W    =", "(         )", " (_)___(_) "},
};
static const uint8_t chonk_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const chonk_5f[][5] = {
  {" /\\_____/\\ ", "( ^     ^ )", "=    u    =", "(         )", " (_)___(_) "},
  {" /\\_____/\\ ", "( ^     ^ )", "=    u    =", "( #     # )", " (_)___(_) "},
};
static const uint8_t chonk_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const dragon_0f[][5] = {
  {"           ", "  Y-----Y  ", " ( -   - ) ", " (  . .  )~", "  `-----'  "},
  {"         o ", "  Y-----Y  ", " ( _   _ ) ", " (  . .  )~", "  `-----'  "},
};
static const uint8_t dragon_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const dragon_1f[][5] = {
  {"  Y-----Y  ", "/( -   - )\\", "\\(  . .  )/", "  ( === )~~", "  (_) (_)  "},
  {"  Y-----Y  ", "/( _   _ )\\", "\\(  . .  )/", "  ( === )~ ", "  (_) (_)  "},
  {"  Y-----Y  ", "/( o   o )\\", "\\(  . .  )/", "  ( === )~ ", "  (_) (_)  "},
};
static const uint8_t dragon_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const dragon_2f[][5] = {
  {"  Y-----Y  ", "/( -   - )\\", "\\(  o o  )/", "  ( === )~~", "  (_) (_)  "},
  {"  Y-----Y o", "/( -   - )\\", "\\(  . .  )/", "  ( === )~ ", "  (_) (_)  "},
  {"o Y-----Y  ", "/( -   - )\\", "\\(  . .  )/", "  ( === )~~", "  (_) (_)  "},
};
static const uint8_t dragon_2s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const dragon_3f[][5] = {
  {"  Y-----Y  ", "\\( O   O )/", " (   o   ) ", "  ( === )~~", "  (_) (_)  "},
  {"  Y-----Y  ", "/( O   O )\\", "\\(   o   )/", "  ( === )~~", "  (_) (_)  "},
};
static const uint8_t dragon_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const dragon_4f[][5] = {
  {"  Y-----Y  ", "\\( ^   ^ )/", " (  \\_/  ) ", "  ( === )~~", " (_)   (_) "},
  {"  Y-----Y  ", "/( ^   ^ )\\", "\\(  \\_/  )/", "  ( === )~*", "  (_) (_)  "},
};
static const uint8_t dragon_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const dragon_5f[][5] = {
  {"  Y-----Y  ", "/( ^   ^ )\\", "\\(  \\_/  )/", "  ( === )~~", "  (_) (_)  "},
  {"  Y-----Y  ", "/( ^   ^ )\\", "\\(  \\_/  )/", "  ( <3  )~ ", "  (_) (_)  "},
};
static const uint8_t dragon_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const duck_0f[][5] = {
  {"           ", "    ______ ", "  ((- )~  /", "   `-----' ", "~~~~~~~~~~~"},
  {"           ", "    ______ ", "  ((- )~  /", "   `-----' ", "-~-~-~-~-~-"},
};
static const uint8_t duck_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const duck_1f[][5] = {
  {"   __      ", " <(o )___/ ", "  (  ~~  ) ", "   `----'  ", "~~~~~~~~~~~"},
  {"   __      ", " <(- )___/ ", "  (  ~~  ) ", "   `----'  ", "-~-~-~-~-~-"},
  {"   __      ", " <(o )___/ ", "  (  ~~  ) ", "   `----'  ", "-~-~-~-~-~-"},
};
static const uint8_t duck_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const duck_2f[][5] = {
  {"   __      ", " <(v )___/ ", "  (  ~~  ) ", "   `----'  ", "-~-~-~-~-~-"},
  {"   __      ", " <(v )___/ ", "  (  ^^  ) ", "   `----'  ", "~~~~~~~~~~~"},
};
static const uint8_t duck_2s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const duck_3f[][5] = {
  {"   __ !    ", " =(O )___/ ", "  ( \\/\\/ ) ", "   `----'  ", "~~~~~~~~~~~"},
  {"   __      ", " <(O )___/ ", "  (  ~~  ) ", "   `----'  ", "-~-~-~-~-~-"},
};
static const uint8_t duck_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const duck_4f[][5] = {
  {"   __      ", " =(^ )___/ ", "  ( \\/\\/ ) ", "   `----'  ", "-~-~-~-~-~-"},
  {"   __      ", " <(^ )___/ ", "  ( /\\/\\ ) ", "   `----'  ", "~~~~~~~~~~~"},
};
static const uint8_t duck_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const duck_5f[][5] = {
  {"   __      ", " <(^ )___/ ", "  (  <3  ) ", "   `----'  ", "~~~~~~~~~~~"},
  {"   __      ", " <(^ )___/ ", "  (  ~~  ) ", "   `----'  ", "-~-~-~-~-~-"},
};
static const uint8_t duck_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const ghost_0f[][5] = {
  {"   .---.   ", "  / - - \\  ", " |   _   | ", " |       | ", " \\/\\/^\\/\\/ "},
  {"   .---.   ", "  / - - \\  ", " |   _   | ", " |       | ", " /\\/\\v/\\/\\ "},
};
static const uint8_t ghost_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const ghost_1f[][5] = {
  {"   .---.   ", "  / o o \\  ", " |   o   | ", " |       | ", " \\/\\/^\\/\\/ "},
  {"   .---.   ", "  / - - \\  ", " |   o   | ", " |       | ", " /\\/\\v/\\/\\ "},
  {"   .---.   ", "  / o o \\  ", " |   o   | ", " |       | ", " /\\/\\v/\\/\\ "},
};
static const uint8_t ghost_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const ghost_2f[][5] = {
  {"   .---.   ", "  / v v \\  ", "~|   -   | ", " |       | ", " \\/\\/^\\/\\/ "},
  {"   .---.   ", "  / v v \\  ", " |   -   |~", " |       | ", " /\\/\\v/\\/\\ "},
};
static const uint8_t ghost_2s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const ghost_3f[][5] = {
  {"   .---.   ", " \\/ O O \\/ ", " |   O   | ", " /\\/\\v/\\/\\ ", "           "},
  {"   .---.   ", "  / O O \\  ", "\\|   O   |/", " |       | ", " \\/\\/^\\/\\/ "},
};
static const uint8_t ghost_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const ghost_4f[][5] = {
  {"   .---.   ", " \\/ ^ ^ \\/ ", " |   w   | ", " /\\/\\v/\\/\\ ", "           "},
  {"   .---.   ", "  / ^ ^ \\  ", "\\|   w   |/", " |       | ", " \\/\\/^\\/\\/ "},
};
static const uint8_t ghost_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const ghost_5f[][5] = {
  {"   .---.   ", "  / ^ ^ \\  ", " |   u   | ", " |       | ", " \\/\\/^\\/\\/ "},
  {"   .---.   ", "  / ^ ^ \\  ", " |   u   | ", " |       | ", " /\\/\\v/\\/\\ "},
};
static const uint8_t ghost_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const goose_0f[][5] = {
  {"           ", "           ", "  ._____,  ", "  ((-)~> ) ", "   `-----' "},
  {"           ", "           ", "  ._____,  ", "  ((_)~> ) ", "   `-----' "},
};
static const uint8_t goose_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const goose_1f[][5] = {
  {" __        ", "<(o)       ", "  ||_____, ", "  ( ~~>  ) ", "   `-||-'  "},
  {" __        ", "<(-)       ", "  ||_____, ", "  ( ~~>  ) ", "   `-||-'  "},
  {" __        ", "<(o)       ", "  ||_____, ", "  ( ~~>  ) ", "   `|--|'  "},
};
static const uint8_t goose_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const goose_2f[][5] = {
  {" __        ", "<(v)       ", "  ||_____, ", "  ( ~~>  ) ", "   `/-|-'  "},
  {" __        ", "<(v)       ", "  ||_____, ", "  ( ~~>  ) ", "   `-|-\\'  "},
};
static const uint8_t goose_2s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const goose_3f[][5] = {
  {" __ HONK!  ", "=(O)       ", "  ||_/^\\_, ", "  ( ~~>  ) ", "   `-||-'  "},
  {" __        ", "<(O)       ", "  ||_____, ", "  ( ~~>  ) ", "   `-||-'  "},
};
static const uint8_t goose_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const goose_4f[][5] = {
  {" __        ", "=(^)       ", "  ||_/^\\_, ", "  ( ~~>  ) ", "   `-||-'  "},
  {" __        ", "<(^)       ", "  ||_____, ", "  ( ~~>  ) ", "   `|--|'  "},
};
static const uint8_t goose_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const goose_5f[][5] = {
  {" __        ", "<(^)       ", "  ||_____, ", "  (  <3  ) ", "   `-||-'  "},
  {" __        ", "<(^)       ", "  ||_____, ", "  ( ~~>  ) ", "   `-||-'  "},
};
static const uint8_t goose_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const mushroom_0f[][5] = {
  {"  .-O-o-.  ", " / o  O  \\ ", "(_________)", "   |- -|   ", "   (___)   "},
  {"  .-O-o-.  ", " / o  O  \\ ", "(_________)", "   |_ _|   ", "   (___)   "},
};
static const uint8_t mushroom_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const mushroom_1f[][5] = {
  {"  .-O-o-.  ", " / o  O  \\ ", "(_________)", "   |o o|   ", "   (_w_)   "},
  {"  .-O-o-.  ", " / o  O  \\ ", "(_________)", "   |- -|   ", "   (_w_)   "},
  {"  .-o-O-.  ", " / O  o  \\ ", "(_________)", "   |o o|   ", "   (_w_)   "},
};
static const uint8_t mushroom_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const mushroom_2f[][5] = {
  {" ..-O-o-.. ", " / o  O  \\ ", "(_________)", "   |v v|   ", "   (_-_)   "},
  {". .-o-O-. .", " / O  o  \\ ", "(_________)", "   |v v|   ", "   (_-_)   "},
};
static const uint8_t mushroom_2s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const mushroom_3f[][5] = {
  {"  .-O-o-.  ", " / o  O  \\ ", "(_________)", "  \\|O O|/  ", "   (_o_)   "},
  {"  .-o-O-.  ", " / O  o  \\ ", "(_________)", "   |O O|   ", "   (_o_)   "},
};
static const uint8_t mushroom_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const mushroom_4f[][5] = {
  {" *.-O-o-.* ", " / o  O  \\ ", "(_________)", "  \\|^ ^|/  ", "   (_w_)   "},
  {"* .-o-O-. *", " / O  o  \\ ", "(_________)", "  /|^ ^|\\  ", "   (_w_)   "},
};
static const uint8_t mushroom_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const mushroom_5f[][5] = {
  {"  .<3-<3.  ", " / o  O  \\ ", "(_________)", "   |^ ^|   ", "   (_u_)   "},
  {"  .-O-o-.  ", " / o  O  \\ ", "(_________)", "   |^ ^|   ", "   (_u_)   "},
};
static const uint8_t mushroom_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const octopus_0f[][5] = {
  {"   .---.   ", "  ( - - )  ", "  (  _  )  ", " _/)\\|/(\\_ ", "(_/ / \\ \\_)"},
  {"   .---.   ", "  ( _ _ )  ", "  (  _  )  ", " _)/ | \\(_ ", "(_) \\ / (_)"},
};
static const uint8_t octopus_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const octopus_1f[][5] = {
  {"   .---.   ", "  ( o o )  ", "  (  -  )  ", " _/)\\|/(\\_ ", "(_/ / \\ \\_)"},
  {"   .---.   ", "  ( - - )  ", "  (  -  )  ", " _/)\\|/(\\_ ", "(_/ / \\ \\_)"},
  {"   .---.   ", "  ( o o )  ", "  (  -  )  ", " _)/ | \\(_ ", "(_) \\ / (_)"},
};
static const uint8_t octopus_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const octopus_2f[][5] = {
  {"   .---.   ", "  ( v v )  ", "  (  -  )  ", " _)/ | \\(_ ", "(_) \\ / (_)"},
  {"   .---.   ", "  ( v v )  ", "  (  -  )  ", " _/)\\|/(\\_ ", "(_/ / \\ \\_)"},
  {"   .---.   ", "  ( v v )  ", "/~(  .  )~\\", "  _)/|\\(_  ", " (_/   \\_) "},
};
static const uint8_t octopus_2s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const octopus_3f[][5] = {
  {"   .---.   ", "  ( O O )  ", "\\_(  o  )_/", "   )\\|/(   ", "  / / \\ \\  "},
  {"   .---.   ", "  ( O O )  ", "  (  o  )  ", " _)/ | \\(_ ", "(_) \\ / (_)"},
};
static const uint8_t octopus_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const octopus_4f[][5] = {
  {"   .---.   ", "  ( ^ ^ )  ", "\\_(  w  )_/", "   )\\|/(   ", "  / / \\ \\  "},
  {"   .---.   ", "  ( ^ ^ )  ", "/~(  w  )~\\", "  _)/|\\(_  ", " (_/   \\_) "},
};
static const uint8_t octopus_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const octopus_5f[][5] = {
  {"   .---.   ", "  ( ^ ^ )  ", "  (  u  )  ", " _/)\\|/(\\_ ", "(_/ / \\ \\_)"},
  {"   .---.   ", "  ( ^ ^ )  ", "  (  u  )  ", " _)/ | \\(_ ", "(_) \\ / (_)"},
};
static const uint8_t octopus_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const owl_0f[][5] = {
  {" /\\_____/\\ ", " ((-) (-)) ", " (   V   ) ", "/(  \"\"\"  )\\", "===w===w==="},
  {" /\\_____/\\ ", " ((_) (_)) ", " (   V   ) ", "/(  \"\"\"  )\\", "===w===w==="},
};
static const uint8_t owl_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const owl_1f[][5] = {
  {" /\\_____/\\ ", " ((o) (o)) ", " (   V   ) ", "/(  \"\"\"  )\\", "===w===w==="},
  {" /\\_____/\\ ", " ((-) (-)) ", " (   V   ) ", "/(  \"\"\"  )\\", "===w===w==="},
  {" /\\_____/\\ ", " ((O) (O)) ", " (   V   ) ", "/(  \"\"\"  )\\", "===w===w==="},
};
static const uint8_t owl_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const owl_2f[][5] = {
  {" /\\_____/\\ ", " ((v) (v)) ", " (   V   ) ", "/(  \"\"\"  )\\", "===w===w==="},
  {" /\\_____/\\ ", " ((>) (>)) ", " (   V   ) ", "/(  \"\"\"  )\\", "===w===w==="},
  {" /\\_____/\\ ", " ((v) (v)) ", "\\(   V   )/", " (  \"\"\"  ) ", "===w===w==="},
};
static const uint8_t owl_2s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const owl_3f[][5] = {
  {" /\\_____/\\ ", " ((O) (O)) ", "\\(   o   )/", " (  \"\"\"  ) ", "===w===w==="},
  {" /\\_____/\\ ", " ((@) (@)) ", " (   o   ) ", "/(  \"\"\"  )\\", "===w===w==="},
};
static const uint8_t owl_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const owl_4f[][5] = {
  {" /\\_____/\\ ", " ((^) (^)) ", "\\(   V   )/", " (  \"\"\"  ) ", "===w===w==="},
  {" /\\_____/\\ ", " ((^) (^)) ", " (   V   ) ", "/(  \"\"\"  )\\", "==w=====w=="},
};
static const uint8_t owl_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const owl_5f[][5] = {
  {" /\\_____/\\ ", " ((^) (^)) ", " (   V   ) ", "/(  \"\"\"  )\\", "===w===w==="},
  {" /\\_____/\\ ", " ((^) (^)) ", " (   u   ) ", "/(  \"\"\"  )\\", "===w===w==="},
};
static const uint8_t owl_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const penguin_0f[][5] = {
  {"   .---.   ", "  ( - - )  ", " /(  V  )\\ ", "/ (  :  ) \\", "  `w---w'  "},
  {"   .---.   ", "  ( _ _ )  ", " /(  V  )\\ ", "/ (  :  ) \\", "  `w---w'  "},
};
static const uint8_t penguin_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const penguin_1f[][5] = {
  {"   .---.   ", "  ( o o )  ", " /(  V  )\\ ", "/ (  :  ) \\", "  `w---w'  "},
  {"   .---.   ", "  ( - - )  ", " /(  V  )\\ ", "/ (  :  ) \\", "  `w---w'  "},
  {"   .---.   ", "  ( o o )  ", " _(  V  )_ ", "/ (  :  ) \\", "  `w---w'  "},
};
static const uint8_t penguin_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const penguin_2f[][5] = {
  {"   .---.   ", "  ( v v )  ", " /(  V  )\\ ", "/ (  :  ) \\", "  w`---'   "},
  {"   .---.   ", "  ( v v )  ", " /(  V  )\\ ", "/ (  :  ) \\", "   `---'w  "},
};
static const uint8_t penguin_2s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const penguin_3f[][5] = {
  {"   .---.   ", "  ( O O )  ", "\\_(  o  )_/", "  (  :  )  ", "  `w---w'  "},
  {"   .---.   ", "  ( O O )  ", " /(  o  )\\ ", "/ (  :  ) \\", "  `w---w'  "},
};
static const uint8_t penguin_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const penguin_4f[][5] = {
  {"   .---.   ", "  ( ^ ^ )  ", "\\_(  V  )_/", "  (  :  )  ", "  w`---'   "},
  {"   .---.   ", "  ( ^ ^ )  ", " _(  V  )_ ", "/ (  :  ) \\", "   `---'w  "},
};
static const uint8_t penguin_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const penguin_5f[][5] = {
  {"   .---.   ", "  ( ^ ^ )  ", " /(  V  )\\ ", "/ (  :  ) \\", "  `w---w'  "},
  {"   .---.   ", "  ( ^ ^ )  ", " /(  u  )\\ ", "/ (  :  ) \\", "  `w---w'  "},
};
static const uint8_t penguin_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const rabbit_0f[][5] = {
  {"           ", "           ", "  .-----.  ", " (=(- -) )o", "  (_)---'  "},
  {"           ", "           ", "  .-----.  ", " (=(_ _) )o", "  (_)---'  "},
};
static const uint8_t rabbit_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const rabbit_1f[][5] = {
  {"   () ()   ", "   || ||   ", "  ( o o )  ", " =(  Y  )= ", "  (\")_(\")o "},
  {"   () ()   ", "   || ||   ", "  ( - - )  ", " =(  Y  )= ", "  (\")_(\")o "},
  {"   ()      ", "   || ==)  ", "  ( o o )  ", " =(  Y  )= ", "  (\")_(\")o "},
};
static const uint8_t rabbit_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const rabbit_2f[][5] = {
  {"   () ()   ", "   || ||   ", "  ( v v )  ", " =(  Y  )= ", "  (\")_(\")o "},
  {"   () ()   ", "   || ||   ", "  ( v v )  ", " -(  Y  )- ", "  (\")_(\")o "},
  {"      ()   ", "  (== ||   ", "  ( v v )  ", " =(  Y  )= ", "  (\")_(\")o "},
};
static const uint8_t rabbit_2s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const rabbit_3f[][5] = {
  {"   () ()   ", "   || ||   ", "  ( O O )  ", " =(  o  )= ", "  (\")_(\")o "},
  {"   ()      ", "   || ==)  ", "  ( O O )  ", " =(  o  )= ", "  (\")_(\")o "},
};
static const uint8_t rabbit_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const rabbit_4f[][5] = {
  {"   ()      ", "   || ==)  ", "  ( ^ ^ )  ", " =(  w  )= ", "  (\")_(\")o "},
  {"      ()   ", "  (== ||   ", "  ( ^ ^ )  ", " =(  w  )= ", "  (\")_(\")o "},
  {"   () ()   ", "   || ||   ", "  ( ^ ^ )  ", " =(  w  )= ", "  (\") (\")o "},
};
static const uint8_t rabbit_4s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const rabbit_5f[][5] = {
  {"   () ()   ", "   || ||   ", "  ( ^ ^ )  ", " =(  u  )= ", "  (\")_(\")o "},
  {"   ()      ", "   || ==)  ", "  ( ^ ^ )  ", " =(  u  )= ", "  (\")_(\")o "},
};
static const uint8_t rabbit_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const robot_0f[][5] = {
  {"     .     ", "  .__|__.  ", " d|[- -]|b ", "  | zzz |  ", "  '-o-o-'  "},
  {"     .     ", "  .__|__.  ", " d|[_ _]|b ", "  | ... |  ", "  '-o-o-'  "},
};
static const uint8_t robot_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const robot_1f[][5] = {
  {"     o     ", "  .__|__.  ", " d|[o o]|b ", "  | === |  ", "  '-o-o-'  "},
  {"     o     ", "  .__|__.  ", " d|[- -]|b ", "  | === |  ", "  '-o-o-'  "},
  {"     *     ", "  .__|__.  ", " d|[o o]|b ", "  | =-= |  ", "  '-o-o-'  "},
};
static const uint8_t robot_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const robot_2f[][5] = {
  {"     *     ", "  .__|__.  ", " d|[# #]|b ", "  | =-- |  ", "  '-o-O-'  "},
  {"     o     ", "  .__|__.  ", " d|[# #]|b ", "  | -=- |  ", "  '-O-o-'  "},
  {"     *     ", "  .__|__.  ", " d|[# #]|b ", "  | --= |  ", "  '-o-O-'  "},
};
static const uint8_t robot_2s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const robot_3f[][5] = {
  {"     *     ", "  .__|__.  ", " \\|[O O]|/ ", "  | !!! |  ", "  '-o-o-'  "},
  {"     o     ", "  .__|__.  ", " d|[O O]|b ", "  | === |  ", "  '-o-o-'  "},
};
static const uint8_t robot_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const robot_4f[][5] = {
  {"     *     ", "  .__|__.  ", " \\|[^ ^]|/ ", "  | \\_/ |  ", "  '-O-o-'  "},
  {"     o     ", "  .__|__.  ", " /|[^ ^]|\\ ", "  | \\_/ |  ", "  '-o-O-'  "},
};
static const uint8_t robot_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const robot_5f[][5] = {
  {"     *     ", "  .__|__.  ", " d|[^ ^]|b ", "  | <3  |  ", "  '-o-o-'  "},
  {"     o     ", "  .__|__.  ", " d|[^ ^]|b ", "  |  <3 |  ", "  '-o-o-'  "},
};
static const uint8_t robot_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const snail_0f[][5] = {
  {"  ____     ", " /  _ \\    ", "| (@)  |_  ", " \\____/_-_)", "~~~~~~~~~~~"},
  {"  ____     ", " /  _ \\    ", "| (@)  |_  ", " \\____/___)", "-~-~-~-~-~-"},
};
static const uint8_t snail_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const snail_1f[][5] = {
  {"  ____  o o", " /  _ \\ \\|/", "| (@)  |  )", " \\____/__u)", "~~~~~~~~~~~"},
  {"  ____  - -", " /  _ \\ \\|/", "| (@)  |  )", " \\____/__u)", "~~~~~~~~~~~"},
  {"  ____  o o", " /  _ \\ \\|/", "| (@)  |  )", " \\____/__u)", "-~-~-~-~-~-"},
};
static const uint8_t snail_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const snail_2f[][5] = {
  {"  ____  o o", " /  _ \\ \\|/", "| (@)  |  )", " \\____/__-)", "-~-~-~-~-~-"},
  {"  ____  o o", " /  _ \\ \\|/", "| (@)  |  )", " \\____/__-)", "~~~~~~~~~~~"},
  {"  ____  - -", " /  _ \\ \\|/", "| (@)  |  )", " \\____/__.)", "-~-~-~-~-~-"},
};
static const uint8_t snail_2s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const snail_3f[][5] = {
  {"  ____  O O", " /  _ \\ \\|/", "| (@)  |  )", " \\____/__o)", "~~~~~~~~~~~"},
  {"  ____  O O", " /  _ \\ |||", "| (@)  |  )", " \\____/__o)", "~~~~~~~~~~~"},
};
static const uint8_t snail_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const snail_4f[][5] = {
  {"  ____  ^ ^", " /  _ \\ \\|/", "| (@)  |  )", " \\____/__w)", "-~-~-~-~-~-"},
  {"  ____  * *", " /  _ \\ \\|/", "| (@)  |  )", " \\____/__w)", "~~~~~~~~~~~"},
};
static const uint8_t snail_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const snail_5f[][5] = {
  {"  ____  ^ ^", " /  _ \\ \\|/", "| (@)  |  )", " \\____/__u)", "~~~~~~~~~~~"},
  {"  ____  ^ ^", " / <3 \\ \\|/", "| (@)  |  )", " \\____/__u)", "-~-~-~-~-~-"},
};
static const uint8_t snail_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const turtle_0f[][5] = {
  {" _____     ", "/ # # \\    ", "|_#_#_|_   ", "(_______-) ", "           "},
  {" _____     ", "/ # # \\    ", "|_#_#_|_   ", "(_______=) ", "           "},
};
static const uint8_t turtle_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const turtle_1f[][5] = {
  {" _____     ", "/ # # \\ .-.", "|_#_#_|(o )", "(_______)' ", " UU   UU   "},
  {" _____     ", "/ # # \\ .-.", "|_#_#_|(- )", "(_______)' ", " UU   UU   "},
  {" _____  __ ", "/ # # \\(o )", "|_#_#_| || ", "(_______)' ", " UU   UU   "},
};
static const uint8_t turtle_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const turtle_2f[][5] = {
  {" _____     ", "/ # # \\ .-.", "|_#_#_|(v )", "(_______)' ", " UU   UU   "},
  {" _____     ", "/ # # \\ .-.", "|_#_#_|(v )", "(_______)' ", "  UU   UU  "},
};
static const uint8_t turtle_2s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const turtle_3f[][5] = {
  {" _____  __ ", "/ # # \\(O )", "|_#_#_| || ", "(_______)' ", " UU   UU   "},
  {" _____     ", "/ # # \\ .-.", "|_#_#_|(O )", "(_______)' ", " UU   UU   "},
};
static const uint8_t turtle_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const turtle_4f[][5] = {
  {" _____  __ ", "/ # # \\(^ )", "|_#_#_| || ", "(_______)' ", " UU   UU   "},
  {" _____     ", "/ # # \\ .-.", "|_#_#_|(^ )", "(_______)' ", "  UU   UU  "},
};
static const uint8_t turtle_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const turtle_5f[][5] = {
  {" _____     ", "/ # # \\ .-.", "|_#_#_|(^ )", "(_______)' ", " UU   UU   "},
  {" _____     ", "/ <3  \\ .-.", "|_#_#_|(^ )", "(_______)' ", " UU   UU   "},
};
static const uint8_t turtle_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
// not from claude-desktop-buddy: alien, bat, bug, crab, frog and sprout
static const char *const alien_0f[][5] = {
  {"   .---.   ", " ( - - - ) ", " _(  _  )_ ", "(_._._._._)", "  |_   _|  "},
  {"  ..---..  ", " ( - - - ) ", " _(  o  )_ ", "(_._._._._)", "  |_   _|  "},
};
static const uint8_t alien_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const alien_1f[][5] = {
  {"  o.---.o  ", " ( o o o ) ", " _(  -  )_ ", "(_o_o_o_o_)", "   '   '   "},
  {"  o.---.o  ", " ( - - - ) ", " _(  -  )_ ", "(_o_o_o_o_)", "   '   '   "},
  {"  o.---.o  ", " ( o o o ) ", " _(  -  )_ ", "(_o_o_o_o_)", "    ' '    "},
};
static const uint8_t alien_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const alien_2f[][5] = {
  {"  o.---.o  ", " ( O - - ) ", " _(  .  )_ ", "(_*_o_o_o_)", "   '   '   "},
  {"  o.---.o  ", " ( - O - ) ", " _(  .  )_ ", "(_o_*_*_o_)", "   '   '   "},
  {"  o.---.o  ", " ( - - O ) ", " _(  .  )_ ", "(_o_o_o_*_)", "   '   '   "},
};
static const uint8_t alien_2s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const alien_3f[][5] = {
  {"  *.---.*  ", " ( O O O ) ", " _(  o  )_ ", "(_*_*_*_*_)", " / / | \\ \\ "},
  {"  o.---.o  ", " ( O O O ) ", " _(  o  )_ ", "(_o_o_o_o_)", "  / / \\ \\  "},
};
static const uint8_t alien_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const alien_4f[][5] = {
  {"  *.---.*  ", " ( ^ ^ ^ ) ", " _(  w  )_ ", "(_*_o_*_o_)", "  * ' ' *  "},
  {"  o.---.o  ", " ( ^ ^ ^ ) ", " _(  w  )_ ", "(_o_*_o_*_)", "   ' * '   "},
};
static const uint8_t alien_4s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const alien_5f[][5] = {
  {"  o.---.o  ", " ( ^ ^ ^ ) ", " _(  u  )_ ", "(_o_o_o_o_)", "   '   '   "},
  {"  *.---.*  ", " ( ^ ^ ^ ) ", " _(  u  )_ ", "(_<3_o_<3_)", "   '   '   "},
};
static const uint8_t alien_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const bat_0f[][5] = {
  {"====\" \"====", "  /(   )\\  ", "  |\\ - /|  ", "  \\(- -)/  ", "   \\/-\\/   "},
  {"====\" \"====", "  /(   )\\  ", "  |\\ - /|  ", "  \\(_ _)/  ", "   \\/-\\/   "},
};
static const uint8_t bat_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const bat_1f[][5] = {
  {"   /\\_/\\   ", "/\\ (o o) /\\", "| \\( v )/ |", "\\/\\(___)/\\/", "    \" \"    "},
  {"   /\\_/\\   ", "/\\ (- -) /\\", "| \\( v )/ |", "\\/\\(___)/\\/", "    \" \"    "},
  {"   /\\_/\\   ", "/\\ (o o) /\\", "| \\( w )/ |", "\\/\\(___)/\\/", "    \" \"    "},
};
static const uint8_t bat_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const bat_2f[][5] = {
  {"/\\ /\\_/\\ /\\", "| \\(o o)/ |", "\\/\\( v )/\\/", "   (___)   ", "    \" \"    "},
  {"   /\\_/\\   ", "  _(o o)_  ", " / ( v ) \\ ", "/\\/(___)\\/\\", "    \" \"    "},
  {"   /\\_/\\   ", "  _(v v)_  ", " / ( v ) \\ ", "/\\/(___)\\/\\", "    \" \"    "},
};
static const uint8_t bat_2s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const bat_3f[][5] = {
  {"/\\ /\\_/\\ /\\", "| \\(O O)/ |", "\\/\\( o )/\\/", "   (___)   ", "    \" \"    "},
  {"   /\\_/\\   ", "  _(O O)_  ", " / ( o ) \\ ", "/\\/(___)\\/\\", "    \" \"    "},
};
static const uint8_t bat_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const bat_4f[][5] = {
  {"/\\ /\\_/\\ /\\", "| \\(^ ^)/ |", "\\/\\( w )/\\/", "   (___)   ", "    \" \"    "},
  {"   /\\_/\\   ", "  _(^ ^)_  ", " / ( w ) \\ ", "/\\/(___)\\/\\", "    \" \"    "},
  {"    \" \"    ", "  /(   )\\  ", "  |\\ m /|  ", "  \\(^ ^)/  ", "   \\/-\\/   "},
};
static const uint8_t bat_4s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const bat_5f[][5] = {
  {"   /\\_/\\   ", "/\\ (^ ^) /\\", "| \\( u )/ |", "\\/\\(___)/\\/", "    \" \"    "},
  {"   /\\_/\\   ", "/\\ (^ ^) /\\", "| \\( w )/ |", "\\/\\(___)/\\/", "    \" \"    "},
};
static const uint8_t bat_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const bug_0f[][5] = {
  {"=====|=====", "   /===\\   ", "   |- -|   ", "   |===|   ", "    \\=/    "},
  {"=====|=====", "   /=-=\\   ", "   |_ _|   ", "   |===|   ", "    \\=/    "},
};
static const uint8_t bug_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const bug_1f[][5] = {
  {"       \\ / ", "  _ _ .---.", " ( ( (o o )", "(_(_(_ w _)", " \" \" \" \" \" "},
  {"       \\ / ", "  _ _ .---.", " ( ( (- - )", "(_(_(_ w _)", " \" \" \" \" \" "},
  {"       | | ", "  _ _ .---.", " ( ( (o o )", "(_(_(_ w _)", " \" \" \" \" \" "},
};
static const uint8_t bug_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const bug_2f[][5] = {
  {"       \\ / ", "  _ _ .---.", " ( ( (v v )", "(_(_(_ - _)", " \" \" \" \" \" "},
  {"       | | ", " _/^\\_.---.", "(_/ \\(v v )", "     (_ -_)", "\" \"    \" \" "},
};
static const uint8_t bug_2s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const bug_3f[][5] = {
  {"       ! ! ", "  _ _ .---.", " ( ( (O O )", "(_(_(_ o _)", " \" \" \" \" \" "},
  {"       \\ / ", "  _ _ .---.", " ( ( (O O )", "(_(_(_ o _)", "\" \" \" \" \" \""},
};
static const uint8_t bug_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const bug_4f[][5] = {
  {"       \\ / ", "  _ _ .---.", " ( ( (^ ^ )", "(_(_(_ w _)", " \" \" \" \" \" "},
  {"=====|=====", "   /===\\   ", "   |^ ^|   ", "   |===|   ", "    \\=/    "},
  {" __ \\ / __ ", "(  )^ ^(  )", " )  (w)  ( ", "(_/ |_| \\_)", "     \"     "},
  {"    \\ /    ", "  ()^ ^()  ", "  (|(w)|)  ", "   (|_|)   ", "     \"     "},
};
static const uint8_t bug_4s[] = {0,1,1,2,3,2,3,2,3,2,3,2,3,2,3,2};
static const char *const bug_5f[][5] = {
  {"       <3  ", "  _ _ .---.", " ( ( (^ ^ )", "(_(_(_ u _)", " \" \" \" \" \" "},
  {"       \\ / ", "  _ _ .---.", " ( ( (^ ^ )", "(_(_(_ u _)", " \" \" \" \" \" "},
};
static const uint8_t bug_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const crab_0f[][5] = {
  {"           ", "           ", "  .-----.  ", "()( - - )()", ".:.:.:.:.:."},
  {"           ", "       o   ", "  .-----.  ", "()( _ _ )()", ".:.:.:.:.:."},
};
static const uint8_t crab_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const crab_1f[][5] = {
  {"(\\/)   (\\/)", "\\_o___o_/", "(   w   )", "(_______)", "//   \\\\"},
  {"(\\/)   (\\/)", "\\_-___-_/", "(   w   )", "(_______)", "//   \\\\"},
  {"(||)   (\\/)", "\\_o___o_/", "(   w   )", "(_______)", "//   \\\\"},
  {"(\\/)   (||)", "\\_o___o_/", "(   w   )", "(_______)", "//   \\\\"},
  {"(\\/)   (\\/)", "\\_^___^_/", "(   w   )", "(_______)", "\\\\   //"},
};
static const uint8_t crab_1s[] = {0,0,1,0,2,0,2,0,0,1,0,3,0,3,4,4};
static const char *const crab_2f[][5] = {
  {"(\\/)   (||)", "\\_v___v_/", "(   -   )", "(_______)", "//   \\\\"},
  {"(||)   (\\/)", "\\_v___v_/", "(   -   )", "(_______)", "\\\\   //"},
  {"(||)   (||)", "\\_v___v_/", "(  ...  )", "(_______)", "//   \\\\"},
};
static const uint8_t crab_2s[] = {0,1,0,1,0,1,2,2,0,1,0,1,0,1,2,2};
static const char *const crab_3f[][5] = {
  {"(\\/)   (\\/)", "\\_O___O_/", "(   o   )", "(_______)", "//   \\\\"},
  {"(||)   (||)", "\\_O___O_/", "(   o   )", "(_______)", "//   \\\\"},
  {"(\\/)   (\\/)", "\\_O___O_/", "(   o   )", "(_______)", "\\\\   //"},
};
static const uint8_t crab_3s[] = {0,1,0,1,2,1,2,1,0,1,0,1,2,1,2,1};
static const char *const crab_4f[][5] = {
  {"(\\/)      *", "\\_^___^_/", "(   w   )", "(_______)", "//   \\\\"},
  {"*      (\\/)", "\\_^___^_/", "(   w   )", "(_______)", "\\\\   //"},
  {"(\\/)   (\\/)", "\\_^___^_/", "(   W   )", "(_______)", "//   \\\\"},
};
static const uint8_t crab_4s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const crab_5f[][5] = {
  {"(<3)   (<3)", "\\_^___^_/", "(   u   )", "(_______)", "//   \\\\"},
  {"(<3)   (<3)", "\\_^___^_/", "( # u # )", "(_______)", "//   \\\\"},
  {"(\\/)   (\\/)", "\\_^___^_/", "( # u # )", "(_______)", "//   \\\\"},
};
static const uint8_t crab_5s[] = {2,2,0,0,1,1,0,0,2,2,0,0,1,1,1,1};
static const char *const frog_0f[][5] = {
  {"           ", " (-)___(-) ", " (  ---  ) ", " (\")___(\") ", "(=========)"},
  {"           ", " (_)___(_) ", " (   o   ) ", " (\")___(\") ", "(=========)"},
};
static const uint8_t frog_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const frog_1f[][5] = {
  {" (o)___(o) ", " (  . .  ) ", " ( '---' ) ", " (\")___(\") ", "(=========)"},
  {" (-)___(-) ", " (  . .  ) ", " ( '---' ) ", " (\")___(\") ", "(=========)"},
  {" (o)___(o)'", " (  . .  ) ", " (  ---  ) ", " (\")___(\") ", "(=========)"},
};
static const uint8_t frog_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const frog_2f[][5] = {
  {" (o)___(o)*", " (  . .  ) ", " (  ---  ) ", " (\")___(\") ", "(=========)"},
  {"*(o)___(o) ", " (  . .  ) ", " (  ---  ) ", " (\")___(\") ", "(=========)"},
  {" (^)___(^) ", " (  . .  ) ", " (  (O)  ) ", " (\")___(\") ", "(=========)"},
};
static const uint8_t frog_2s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const frog_3f[][5] = {
  {" (O)___(O) ", " (  . .  ) ", " (   o   ) ", " (\")___(\") ", "(=========)"},
  {" (O)___(O) ", " (  ! !  ) ", " (   O   ) ", " (\")___(\") ", "(=========)"},
};
static const uint8_t frog_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const frog_4f[][5] = {
  {" (^)___(^) ", " (  . .  ) ", " ( \\___/ ) ", " (\")___(\") ", "(=========)"},
  {" (^)___(^) ", " (  . .  ) ", " ( \\___/ ) ", " /\"     \"\\ ", "           "},
  {"*(^)___(^)*", " (  . .  ) ", " ( \\___/ ) ", " (\")___(\") ", "(=========)"},
};
static const uint8_t frog_4s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const frog_5f[][5] = {
  {" (^)___(^) ", " (  # #  ) ", " ( '---' ) ", " (\")___(\") ", "(=========)"},
  {" (^)___(^) ", " (  . .  ) ", " ( '---' ) ", " (\")___(\") ", "(=========)"},
};
static const uint8_t frog_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const sprout_0f[][5] = {
  {"   _/|\\_   ", "   .-|-.   ", "  ( - - )  ", "  (  _  )  ", ",.,`---',.,"},
  {"   _/|\\_   ", "   .-|-.   ", "  ( - - )  ", "  (  o  )  ", ",.,`---',.,"},
};
static const uint8_t sprout_0s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const char *const sprout_1f[][5] = {
  {" (~~\\|/~~) ", "   .-|-.   ", "  ( o o )  ", "  (  w  )  ", ",.,`---',.,"},
  {" (~~\\|/~~) ", "   .-|-.   ", "  ( - - )  ", "  (  w  )  ", ",.,`---',.,"},
  {"(~~\\|/~~)  ", "   .-\\-.   ", "  ( o o )  ", "  (  w  )  ", ",.,`---',.,"},
};
static const uint8_t sprout_1s[] = {0,0,1,0,2,2,0,0,1,0,0,2,2,0,0,0};
static const char *const sprout_2f[][5] = {
  {"     .     ", "   .-.-.   ", "  ( v v )  ", "  (  -  )  ", ",.,`---',.,"},
  {"    \\|/    ", "   .-|-.   ", "  ( v v )  ", "  (  -  )  ", ",.,`---',.,"},
  {"  (~\\|/~)  ", "   .-|-.   ", "  ( v v )  ", "  (  -  )  ", ",.,`---',.,"},
  {" (~~\\|/~~) ", "   .-|-.   ", "  ( v v )  ", "  (  -  )  ", ",.,`---',.,"},
};
static const uint8_t sprout_2s[] = {0,0,1,1,2,2,3,3,0,0,1,1,2,2,3,3};
static const char *const sprout_3f[][5] = {
  {"  \\\\\\|///  ", "   .-|-.   ", "  ( O O )  ", "  (  o  )  ", ",.,`---',.,"},
  {" (~~\\|/~~) ", "   .-|-.   ", "  ( O O )  ", "  (  o  )  ", ",.,`---',.,"},
};
static const uint8_t sprout_3s[] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
static const char *const sprout_4f[][5] = {
  {" (~~{@}~~) ", "   .-|-.   ", "  ( ^ ^ )  ", "  (  w  )  ", ",.,`---',.,"},
  {"(~~{@}~~)  ", "   .-\\-.   ", "  ( ^ ^ )  ", "  (  w  )  ", ",.,`---',.,"},
  {"  (~~{@}~~)", "   .-/-.   ", "  ( ^ ^ )  ", "  (  w  )  ", ",.,`---',.,"},
};
static const uint8_t sprout_4s[] = {0,1,0,1,2,2,0,1,0,1,0,1,2,2,0,1};
static const char *const sprout_5f[][5] = {
  {"  <3 | <3  ", "   .-|-.   ", "  ( ^ ^ )  ", "  (  u  )  ", ",.,`---',.,"},
  {" (~~\\|/~~) ", "   .-|-.   ", "  ( ^ ^ )  ", "  (  u  )  ", ",.,`---',.,"},
};
static const uint8_t sprout_5s[] = {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1};
static const Buddy BUDDIES[] = {
  {"axolotl", 255, 100, 240, {{axolotl_0f, axolotl_0s, 16, 5, 11}, {axolotl_1f, axolotl_1s, 16, 5, 11}, {axolotl_2f, axolotl_2s, 16, 5, 11}, {axolotl_3f, axolotl_3s, 16, 5, 11}, {axolotl_4f, axolotl_4s, 16, 3, 11}, {axolotl_5f, axolotl_5s, 16, 5, 11}}},
  {"blob", 0, 255, 131, {{blob_0f, blob_0s, 16, 5, 12}, {blob_1f, blob_1s, 16, 5, 12}, {blob_2f, blob_2s, 16, 5, 12}, {blob_3f, blob_3s, 16, 5, 12}, {blob_4f, blob_4s, 16, 3, 12}, {blob_5f, blob_5s, 16, 5, 12}}},
  {"cactus", 0, 230, 70, {{cactus_0f, cactus_0s, 16, 5, 12}, {cactus_1f, cactus_1s, 16, 5, 12}, {cactus_2f, cactus_2s, 16, 5, 12}, {cactus_3f, cactus_3s, 16, 5, 12}, {cactus_4f, cactus_4s, 16, 3, 12}, {cactus_5f, cactus_5s, 16, 5, 12}}},
  {"capybara", 205, 140, 80, {{capybara_0f, capybara_0s, 16, 5, 12}, {capybara_1f, capybara_1s, 16, 5, 12}, {capybara_2f, capybara_2s, 16, 5, 12}, {capybara_3f, capybara_3s, 16, 5, 12}, {capybara_4f, capybara_4s, 16, 3, 12}, {capybara_5f, capybara_5s, 16, 5, 12}}},
  {"cat", 230, 110, 60, {{cat_0f, cat_0s, 16, 5, 12}, {cat_1f, cat_1s, 16, 5, 12}, {cat_2f, cat_2s, 16, 5, 12}, {cat_3f, cat_3s, 16, 5, 12}, {cat_4f, cat_4s, 16, 3, 12}, {cat_5f, cat_5s, 16, 5, 12}}},
  {"chonk", 255, 165, 0, {{chonk_0f, chonk_0s, 16, 5, 12}, {chonk_1f, chonk_1s, 16, 5, 12}, {chonk_2f, chonk_2s, 16, 5, 12}, {chonk_3f, chonk_3s, 16, 5, 12}, {chonk_4f, chonk_4s, 16, 3, 12}, {chonk_5f, chonk_5s, 16, 5, 12}}},
  {"dragon", 255, 80, 60, {{dragon_0f, dragon_0s, 16, 5, 12}, {dragon_1f, dragon_1s, 16, 5, 12}, {dragon_2f, dragon_2s, 16, 5, 12}, {dragon_3f, dragon_3s, 16, 5, 12}, {dragon_4f, dragon_4s, 16, 3, 12}, {dragon_5f, dragon_5s, 16, 5, 12}}},
  {"duck", 255, 255, 0, {{duck_0f, duck_0s, 16, 5, 12}, {duck_1f, duck_1s, 16, 5, 12}, {duck_2f, duck_2s, 16, 5, 12}, {duck_3f, duck_3s, 16, 5, 12}, {duck_4f, duck_4s, 16, 3, 12}, {duck_5f, duck_5s, 16, 5, 12}}},
  {"ghost", 255, 255, 255, {{ghost_0f, ghost_0s, 16, 5, 12}, {ghost_1f, ghost_1s, 16, 5, 12}, {ghost_2f, ghost_2s, 16, 5, 12}, {ghost_3f, ghost_3s, 16, 5, 12}, {ghost_4f, ghost_4s, 16, 3, 12}, {ghost_5f, ghost_5s, 16, 5, 12}}},
  {"goose", 255, 255, 255, {{goose_0f, goose_0s, 16, 5, 12}, {goose_1f, goose_1s, 16, 5, 12}, {goose_2f, goose_2s, 16, 5, 12}, {goose_3f, goose_3s, 16, 5, 12}, {goose_4f, goose_4s, 16, 3, 12}, {goose_5f, goose_5s, 16, 5, 12}}},
  {"mushroom", 255, 40, 120, {{mushroom_0f, mushroom_0s, 16, 5, 12}, {mushroom_1f, mushroom_1s, 16, 5, 12}, {mushroom_2f, mushroom_2s, 16, 5, 12}, {mushroom_3f, mushroom_3s, 16, 5, 12}, {mushroom_4f, mushroom_4s, 16, 3, 12}, {mushroom_5f, mushroom_5s, 16, 5, 12}}},
  {"octopus", 180, 70, 255, {{octopus_0f, octopus_0s, 16, 5, 12}, {octopus_1f, octopus_1s, 16, 5, 12}, {octopus_2f, octopus_2s, 16, 5, 12}, {octopus_3f, octopus_3s, 16, 5, 12}, {octopus_4f, octopus_4s, 16, 3, 12}, {octopus_5f, octopus_5s, 16, 5, 12}}},
  {"owl", 200, 155, 100, {{owl_0f, owl_0s, 16, 5, 12}, {owl_1f, owl_1s, 16, 5, 12}, {owl_2f, owl_2s, 16, 5, 12}, {owl_3f, owl_3s, 16, 5, 12}, {owl_4f, owl_4s, 16, 3, 12}, {owl_5f, owl_5s, 16, 5, 12}}},
  {"penguin", 60, 160, 255, {{penguin_0f, penguin_0s, 16, 5, 12}, {penguin_1f, penguin_1s, 16, 5, 12}, {penguin_2f, penguin_2s, 16, 5, 12}, {penguin_3f, penguin_3s, 16, 5, 12}, {penguin_4f, penguin_4s, 16, 3, 12}, {penguin_5f, penguin_5s, 16, 5, 12}}},
  {"rabbit", 255, 255, 255, {{rabbit_0f, rabbit_0s, 16, 5, 12}, {rabbit_1f, rabbit_1s, 16, 5, 12}, {rabbit_2f, rabbit_2s, 16, 5, 12}, {rabbit_3f, rabbit_3s, 16, 5, 12}, {rabbit_4f, rabbit_4s, 16, 3, 12}, {rabbit_5f, rabbit_5s, 16, 5, 12}}},
  {"robot", 200, 205, 215, {{robot_0f, robot_0s, 16, 5, 12}, {robot_1f, robot_1s, 16, 5, 12}, {robot_2f, robot_2s, 16, 5, 12}, {robot_3f, robot_3s, 16, 5, 12}, {robot_4f, robot_4s, 16, 3, 12}, {robot_5f, robot_5s, 16, 5, 12}}},
  {"snail", 230, 60, 245, {{snail_0f, snail_0s, 16, 5, 12}, {snail_1f, snail_1s, 16, 5, 12}, {snail_2f, snail_2s, 16, 5, 12}, {snail_3f, snail_3s, 16, 5, 12}, {snail_4f, snail_4s, 16, 3, 12}, {snail_5f, snail_5s, 16, 5, 12}}},
  {"turtle", 70, 220, 110, {{turtle_0f, turtle_0s, 16, 5, 12}, {turtle_1f, turtle_1s, 16, 5, 12}, {turtle_2f, turtle_2s, 16, 5, 12}, {turtle_3f, turtle_3s, 16, 5, 12}, {turtle_4f, turtle_4s, 16, 3, 12}, {turtle_5f, turtle_5s, 16, 5, 12}}},
  // new pets go at the end: the device saves the position in this list
  {"alien", 40, 210, 230, {{alien_0f, alien_0s, 16, 5, 12}, {alien_1f, alien_1s, 16, 5, 12}, {alien_2f, alien_2s, 16, 5, 12}, {alien_3f, alien_3s, 16, 5, 12}, {alien_4f, alien_4s, 16, 3, 12}, {alien_5f, alien_5s, 16, 5, 12}}},
  {"bat", 165, 150, 255, {{bat_0f, bat_0s, 16, 5, 12}, {bat_1f, bat_1s, 16, 5, 12}, {bat_2f, bat_2s, 16, 5, 12}, {bat_3f, bat_3s, 16, 5, 12}, {bat_4f, bat_4s, 16, 3, 12}, {bat_5f, bat_5s, 16, 5, 12}}},
  {"bug", 255, 190, 70, {{bug_0f, bug_0s, 16, 5, 12}, {bug_1f, bug_1s, 16, 5, 12}, {bug_2f, bug_2s, 16, 5, 12}, {bug_3f, bug_3s, 16, 5, 12}, {bug_4f, bug_4s, 16, 3, 12}, {bug_5f, bug_5s, 16, 5, 12}}},
  {"crab", 255, 100, 60, {{crab_0f, crab_0s, 16, 5, 12}, {crab_1f, crab_1s, 16, 5, 12}, {crab_2f, crab_2s, 16, 5, 12}, {crab_3f, crab_3s, 16, 5, 12}, {crab_4f, crab_4s, 16, 3, 12}, {crab_5f, crab_5s, 16, 5, 12}}},
  {"frog", 70, 205, 80, {{frog_0f, frog_0s, 16, 5, 12}, {frog_1f, frog_1s, 16, 5, 12}, {frog_2f, frog_2s, 16, 5, 12}, {frog_3f, frog_3s, 16, 5, 12}, {frog_4f, frog_4s, 16, 3, 12}, {frog_5f, frog_5s, 16, 5, 12}}},
  {"sprout", 130, 220, 60, {{sprout_0f, sprout_0s, 16, 5, 12}, {sprout_1f, sprout_1s, 16, 5, 12}, {sprout_2f, sprout_2s, 16, 5, 12}, {sprout_3f, sprout_3s, 16, 5, 12}, {sprout_4f, sprout_4s, 16, 3, 12}, {sprout_5f, sprout_5s, 16, 5, 12}}},
};
static const int BUDDY_COUNT = sizeof(BUDDIES) / sizeof(BUDDIES[0]);

inline int buddy_index(const char *name) {
  for (int i = 0; i < BUDDY_COUNT; i++)
    if (strcmp(BUDDIES[i].name, name) == 0) return i;
  return 0;
}

static const uint8_t BUDDY_FONT[] = {0,0,0,0,0,0,0,95,0,0,0,7,0,7,0,20,127,20,127,20,36,42,127,42,18,35,19,8,100,98,54,73,86,32,80,0,8,7,3,0,0,28,34,65,0,0,65,34,28,0,42,28,127,28,42,8,8,62,8,8,0,128,112,48,0,8,8,8,8,8,0,0,96,96,0,32,16,8,4,2,62,81,73,69,62,0,66,127,64,0,114,73,73,73,70,33,65,73,77,51,24,20,18,127,16,39,69,69,69,57,60,74,73,73,49,65,33,17,9,7,54,73,73,73,54,70,73,73,41,30,0,0,20,0,0,0,64,52,0,0,0,8,20,34,65,20,20,20,20,20,0,65,34,20,8,2,1,89,9,6,62,65,93,89,78,124,18,17,18,124,127,73,73,73,54,62,65,65,65,34,127,65,65,65,62,127,73,73,73,65,127,9,9,9,1,62,65,65,81,115,127,8,8,8,127,0,65,127,65,0,32,64,65,63,1,127,8,20,34,65,127,64,64,64,64,127,2,28,2,127,127,4,8,16,127,62,65,65,65,62,127,9,9,9,6,62,65,81,33,94,127,9,25,41,70,38,73,73,73,50,3,1,127,1,3,63,64,64,64,63,31,32,64,32,31,63,64,56,64,63,99,20,8,20,99,3,4,120,4,3,97,89,73,77,67,0,127,65,65,65,2,4,8,16,32,0,65,65,65,127,4,2,1,2,4,64,64,64,64,64,0,3,7,8,0,32,84,84,120,64,127,40,68,68,56,56,68,68,68,40,56,68,68,40,127,56,84,84,84,24,0,8,126,9,2,24,164,164,156,120,127,8,4,4,120,0,68,125,64,0,32,64,64,61,0,127,16,40,68,0,0,65,127,64,0,124,4,120,4,120,124,8,4,4,120,56,68,68,68,56,252,24,36,36,24,24,36,36,24,252,124,8,4,4,8,72,84,84,84,36,4,4,63,68,36,60,64,64,32,124,28,32,64,32,28,60,64,48,64,60,68,40,16,40,68,76,144,144,144,124,68,100,84,76,68,0,8,54,65,0,0,0,119,0,0,0,65,54,8,0,2,1,2,4,2};
// ───────────── state (filled in by the YAML) ─────────────
enum BuddyMood : uint8_t { M_SLEEP, M_IDLE, M_BUSY, M_WAIT, M_PARTY, M_HEART, M_COUNT };
enum StickPage : uint8_t { PG_PET, PG_SESS, PG_CLOCK, PG_COUNT };

// must match the options of the Orientation entity in m5stick.yaml
static const char *const ORIENTATIONS[] = {"landscape", "portrait", "landscape_flipped", "portrait_flipped", "auto"};
inline int orientation_index(const char *name) {
  for (int i = 0; i < 5; i++)
    if (strcmp(ORIENTATIONS[i], name) == 0) return i;
  return 0;
}

struct Stick {
  // claude/state
  int total = 0, run = 0, wait = 0;
  uint32_t ts = 0;
  // claude/usage
  float h5 = 0, d7 = 0, ctx = 0, cost = 0;
  uint32_t r5 = 0, r7 = 0;
  std::string model;
  // device
  float bat = NAN, temp = NAN;
  uint32_t now = 0;
  bool online = true;  // connected to the broker
  int hour = 0, minute = 0, wday = 1, mday = 1, month = 1;
  // settings
  uint32_t clock_after = 60000, off_after = 1800000;
  bool show_clock = true, keep_screen_on = false;
  // internal
  int pet = 0;
  uint8_t page = PG_PET;
  bool screen = true;
  uint32_t tick = 0, ms = 0, busy_ms = 0, touch_ms = 0, mood_until = 0, name_until = 0, online_ms = 0;
  int n_ask = -1, n_heart = -1, n_done = -1;
  uint32_t blink_tick = -100;
  uint8_t flash = M_IDLE;
  bool auto_turn = false;
  uint8_t side = 0;  // where the USB port is, in the order of ORIENTATIONS: 0 left, 1 bottom, 2 right, 3 top
  uint8_t turn_ticks = 0;

  void on_state(int t, int r, int w, uint32_t stamp, int ask, int heart, int done) {
    total = t; run = r; wait = w; ts = stamp;
    if (total > 0) busy_ms = ms;
    if (total > 0 && page == PG_CLOCK && ms - touch_ms > clock_after) page = PG_PET;
    // the first (retained) message only calibrates the counters
    if (n_done >= 0 && done != n_done) { flash = M_PARTY; mood_until = ms + 6000; }
    if (n_heart >= 0 && heart != n_heart) { flash = M_HEART; mood_until = ms + 5000; }
    if (n_ask >= 0 && ask != n_ask) { flash = M_WAIT; mood_until = ms + 6000; blink_tick = tick + 1; page = PG_PET; }
    n_done = done; n_heart = heart; n_ask = ask;
  }

  // call every 200 ms; epoch = 0 until the clock has synced
  void step(uint32_t millis, uint32_t epoch) {
    ms = millis; now = epoch; tick++;
    if (online) online_ms = ms;
    if (now && ts && now > ts + 43200) { total = run = wait = 0; }  // PC off for 12 h
    if (total > 0) busy_ms = ms;
    uint32_t quiet = std::min(ms - busy_ms, ms - touch_ms);
    if (total == 0 && quiet > clock_after) page = show_clock ? PG_CLOCK : PG_PET;
    screen = keep_screen_on || total > 0 || quiet < off_after;
  }

  // o: index in ORIENTATIONS. auto starts from the current side
  void orient(int o) {
    auto_turn = o == 4;
    if (!auto_turn) side = o;
    turn_ticks = 0;
  }
  // call every 200 ms with the acceleration in m/s2, x along the short side of the screen and y along the long side.
  // Turns after 1 s on the new side. Flat on a table, or halfway between two sides, nothing changes
  void tilt(float x, float y) {
    float a = std::fabs(x), b = std::fabs(y);
    int want = a > b ? (x < 0 ? 0 : 2) : (y > 0 ? 1 : 3);
    if (!(std::max(a, b) > 5 && std::max(a, b) > 1.5f * std::min(a, b)) || want == side) turn_ticks = 0;
    else if (++turn_ticks >= 5) { side = want; turn_ticks = 0; }
  }
  bool tall() const { return side % 2; }
  int pages() const { return show_clock ? PG_COUNT : PG_CLOCK; }  // the clock is the last page
  void button_a() { if (wake()) page = (page + 1) % pages(); }
  void button_b() { if (wake()) set_pet((pet + 1) % BUDDY_COUNT); }
  // the name of the new pet shows for 3 s
  void set_pet(int p) { pet = p; page = PG_PET; name_until = ms + 3000; }
  bool wake() { bool on = screen; touch_ms = ms; screen = true; return on; }
  // what is on the screen may be old. Short drops do not count
  bool offline() const { return ms - online_ms > 10000; }
  // approval requested: 3 blinks. Waiting for an answer: blinks until you answer
  bool led() const {
    if (offline()) return false;
    uint32_t n = tick - blink_tick;
    return n < 12 ? n % 4 < 2 : wait > 0 && tick % 5 == 0;
  }

  uint8_t mood() const {
    if (offline()) return M_SLEEP;
    if (wait > 0) return M_WAIT;
    if ((int32_t) (mood_until - ms) > 0) return flash;
    if (run > 0) return M_BUSY;
    return total > 0 ? M_IDLE : M_SLEEP;
  }
  // the window has already reset: show 0 until new data arrives
  float use5() const { return now && r5 && now >= r5 ? 0 : h5; }
  float use7() const { return now && r7 && now >= r7 ? 0 : d7; }
};
inline Stick stick;

// ───────────── drawing ─────────────
template<class C> struct Pal {
  C white{255, 255, 255}, dim{130, 130, 130}, dark{55, 55, 55}, yel{255, 220, 0}, grn{60, 210, 110},
    red{255, 60, 70}, org{230, 110, 60}, blk{0, 0, 0};
};

template<class D, class C> void st_text(D &it, int x, int y, const char *s, C c, int k = 1, int adv = 0, int len = -1) {
  if (!adv) adv = 6 * k;
  if (len < 0) len = strlen(s);
  for (int i = 0; i < len; i++, x += adv) {
    if (s[i] < 33 || s[i] > 126) continue;
    const uint8_t *g = BUDDY_FONT + (s[i] - 32) * 5;
    for (int col = 0; col < 5; col++)
      for (int r = 0; r < 8; r++)
        if (g[col] >> r & 1) it.filled_rectangle(x + col * k, y + r * k, k, k, c);
  }
}
template<class D, class C> void st_right(D &it, int x, int y, const char *s, C c, int k = 1) {
  st_text(it, x - (int) strlen(s) * 6 * k + k, y, s, c, k);
}
template<class D, class C> void st_heart(D &it, int x, int y, int k, C c) {
  static const uint8_t H[5] = {0x0E, 0x1F, 0x3E, 0x1F, 0x0E};
  for (int col = 0; col < 5; col++)
    for (int r = 0; r < 8; r++)
      if (H[col] >> r & 1) it.filled_rectangle(x + col * k, y + r * k, k, k, c);
}
inline int st_pct(float v) { return !(v > 0) ? 0 : v > 100 ? 100 : (int) (v + 0.5f); }

template<class C, class D> void st_pet(D &it, const Stick &s, int cx, int top, int k) {
  const Buddy &b = BUDDIES[s.pet % BUDDY_COUNT];
  const BuddyState &st = b.st[s.mood()];
  const int adv = (st.adv * k + 1) / 2;  // st.adv is for k = 2
  auto &f = st.frames[st.seq[(s.tick / st.div) % st.len]];
  const C c = s.offline() ? Pal<C>().dim : C(b.r, b.g, b.b);
  for (int i = 0; i < 5; i++) {
    const char *l = f[i];
    int n = strlen(l);
    st_text(it, cx - n * adv / 2, top + i * 8 * k, l, c, k, adv, n);
  }
}
template<class C, class D> void st_name(D &it, const Stick &s, int cx, int y, const Pal<C> &p) {
  if ((int32_t) (s.name_until - s.ms) <= 0) return;
  const char *n = BUDDIES[s.pet % BUDDY_COUNT].name;
  int w = strlen(n) * 6;
  it.filled_rectangle(cx - w / 2 - 2, y - 2, w + 3, 12, p.blk);
  st_text(it, cx - w / 2, y, n, p.white);
}
template<class C> C st_usage(const Pal<C> &p, int n) { return n >= 90 ? p.red : n >= 75 ? p.yel : p.white; }

template<class C, class D> void page_pet(D &it, const Stick &s, const Pal<C> &p) {
  st_pet<C>(it, s, 66, 0, 2);
  int t = s.tick, m = s.mood();
  if (m == M_SLEEP) {
    int a = t % 16, z = (t + 8) % 16;
    st_text(it, 92 + a / 2, 18 - a, "z", p.dim);
    st_text(it, 102 + z / 2, 14 - z, "Z", p.white);
  } else if (m == M_PARTY) {
    const C cs[4] = {p.yel, p.grn, p.red, p.white};
    for (int i = 0; i < 7; i++) st_text(it, 4 + (i * 37) % 122, (i * 23 + t * 3) % 88 - 8, "*", cs[i % 4]);
  } else if (m == M_HEART) {
    for (int i = 0; i < 4; i++) st_heart(it, i % 2 ? 114 - i * 3 : 4 + i * 3, 80 - (i * 24 + t * 3) % 96, i % 3 ? 1 : 2, p.red);
  }
  st_name(it, s, 66, 70, p);
  it.filled_rectangle(132, 0, 28, 80, p.blk);
  char u[8];
  const float v[2] = {s.use5(), s.use7()};
  for (int i = 0; i < 2; i++) {
    int n = st_pct(v[i]);
    C c = st_usage(p, n);
    st_text(it, 135, 1 + i * 30, i ? "7d" : "5h", p.dim);
    snprintf(u, sizeof(u), "%2d", n);
    if (n > 99) st_text(it, 135, 15 + i * 30, u, c);
    else st_text(it, 135, 11 + i * 30, u, c, 2);
  }
  if (m == M_WAIT && t % 4 < 2) st_text(it, 135, 63, "!!", p.yel, 2);
}

// portrait, 80x160. The symbols stay around the pet
template<class C, class D> void tall_pet(D &it, const Stick &s, const Pal<C> &p) {
  st_pet<C>(it, s, 40, 50, 1);
  int t = s.tick, m = s.mood();
  if (m == M_SLEEP) {
    int a = t % 16, z = (t + 8) % 16;
    st_text(it, 54 + a / 2, 56 - a, "z", p.dim);
    st_text(it, 62 + z / 2, 52 - z, "Z", p.white);
  } else if (m == M_PARTY) {
    const C cs[4] = {p.yel, p.grn, p.red, p.white};
    // falls behind the pet: hidden between y 42 and 90, except at the edges
    static const uint8_t X[12] = {8, 55, 30, 72, 18, 44, 1, 62, 36, 12, 50, 25};
    for (int i = 0; i < 12; i++) {
      int y = (i * 11 + t * 3) % 135 - 8;
      if (y < 42 || y > 90 || X[i] < 3 || X[i] > 70) st_text(it, X[i], y, "*", cs[i % 4]);
    }
  } else if (m == M_HEART) {
    // rise from the head of the pet
    static const uint8_t X[4] = {14, 52, 33, 64};
    for (int i = 0; i < 4; i++) st_heart(it, X[i], 34 - (i * 12 + t * 2) % 48, i % 2 ? 1 : 2, p.red);
  } else if (m == M_WAIT && t % 4 < 2) {
    st_text(it, 29, 30, "!!", p.yel, 2);
  }
  st_name(it, s, 40, 108, p);
  it.filled_rectangle(0, 127, 80, 33, p.blk);
  it.filled_rectangle(0, 127, 80, 1, p.dark);
  char u[8];
  const float v[2] = {s.use5(), s.use7()};
  for (int i = 0; i < 2; i++) {
    int n = st_pct(v[i]);
    st_text(it, 15 + i * 40, 132, i ? "7d" : "5h", p.dim);
    snprintf(u, sizeof(u), "%2d", n);
    st_text(it, (n > 99 ? 3 : 9) + i * 40, 142, u, st_usage(p, n), 2);
  }
}

template<class C, class D> void page_sess(D &it, const Stick &s, const Pal<C> &p) {
  char u[16];
  const int n[3] = {s.total, s.run, s.wait}, x[3] = {4, 58, 112};
  const char *const l[3] = {"total", "active", "waiting"};
  const C c[3] = {p.white, s.run ? p.grn : p.dim, s.wait ? p.yel : p.dim};
  for (int i = 0; i < 3; i++) {
    snprintf(u, sizeof(u), "%d", std::min(std::max(n[i], 0), 99));
    st_text(it, x[i], 2, u, c[i], 3);
    st_text(it, x[i], 27, l[i], p.dim);
  }
  it.filled_rectangle(0, 38, 160, 1, p.dark);
  st_text(it, 4, 43, s.model.empty() ? "-" : s.model.c_str(), p.white, 1, 0, std::min<int>(std::max<int>(s.model.size(), 1), 17));
  snprintf(u, sizeof(u), "$%.2f", s.cost);
  st_right(it, 157, 43, u, p.grn);
  int k = st_pct(s.ctx);
  C bar = k >= 85 ? p.red : k >= 70 ? p.yel : p.org;
  st_text(it, 4, 58, "ctx", p.dim);
  it.filled_rectangle(26, 58, 102, 8, p.dim);
  it.filled_rectangle(27, 59, 100, 6, p.blk);
  if (k) it.filled_rectangle(27, 59, k, 6, bar);
  snprintf(u, sizeof(u), "%d%%", k);
  st_right(it, 157, 58, u, p.white);
}

template<class C, class D> void tall_sess(D &it, const Stick &s, const Pal<C> &p) {
  char u[16];
  const int n[3] = {s.total, s.run, s.wait};
  const char *const l[3] = {"total", "active", "waiting"};
  const C c[3] = {p.white, s.run ? p.grn : p.dim, s.wait ? p.yel : p.dim};
  for (int i = 0; i < 3; i++) {
    snprintf(u, sizeof(u), "%d", std::min(std::max(n[i], 0), 99));
    st_text(it, 6, 8 + i * 24, u, c[i], 2);
    st_text(it, 34, 14 + i * 24, l[i], p.dim);
  }
  it.filled_rectangle(0, 82, 80, 1, p.dark);
  st_text(it, 4, 93, s.model.empty() ? "-" : s.model.c_str(), p.white, 1, 0, std::min<int>(std::max<int>(s.model.size(), 1), 12));
  snprintf(u, sizeof(u), "$%.2f", s.cost);
  st_text(it, 4, 106, u, p.grn);
  int k = st_pct(s.ctx);
  C bar = k >= 85 ? p.red : k >= 70 ? p.yel : p.org;
  st_text(it, 4, 124, "ctx", p.dim);
  snprintf(u, sizeof(u), "%d%%", k);
  st_right(it, 76, 124, u, p.white);
  it.filled_rectangle(4, 136, 72, 10, p.dim);
  it.filled_rectangle(5, 137, 70, 8, p.blk);
  if (k) it.filled_rectangle(5, 137, 70 * k / 100, 8, bar);
}

template<class C, class D> void page_clock(D &it, const Stick &s, const Pal<C> &p) {
  static const char *const WE[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
  static const char *const ME[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  char u[24];
  const bool tall = s.tall();
  const int w = tall ? 80 : 160, y = tall ? 131 : 65;  // y: battery
  if (tall) {
    snprintf(u, sizeof(u), "%02d", s.hour % 24);
    st_text(it, 18, 16, s.now ? u : "--", s.now ? p.white : p.dim, 4);
    snprintf(u, sizeof(u), "%02d", s.minute % 60);
    st_text(it, 18, 54, s.now ? u : "--", s.now ? p.white : p.dim, 4);
  } else if (s.now) {
    snprintf(u, sizeof(u), "%02d%c%02d", s.hour % 24, s.tick % 10 < 5 ? ':' : ' ', s.minute % 60);
    st_text(it, 10, 8, u, p.white, 5, 28);
  } else {
    st_text(it, 10, 8, "--:--", p.dim, 5, 28);
  }
  if (s.now) {
    snprintf(u, sizeof(u), "%s %d %s", WE[(s.wday + 6) % 7], s.mday % 32, ME[(s.month + 11) % 12]);
    st_text(it, w / 2 - (int) strlen(u) * 3, tall ? 100 : 51, u, p.org);
  }
  if (!std::isnan(s.bat)) {
    int n = st_pct(s.bat);
    it.filled_rectangle(4, y, 16, 9, p.dim);
    it.filled_rectangle(5, y + 1, 14, 7, p.blk);
    it.filled_rectangle(20, y + 2, 2, 5, p.dim);
    if (n >= 10) it.filled_rectangle(6, y + 2, 12 * n / 100, 5, n < 20 ? p.red : p.grn);
    snprintf(u, sizeof(u), "%d%%", n);
    st_text(it, 26, y + 1, u, p.white);
  }
  if (!std::isnan(s.temp)) {
    snprintf(u, sizeof(u), "%dC", (int) s.temp);
    st_right(it, w - 3, y + 1, u, p.dim);
  }
}

template<class C, class D> void st_page(D &it, const Stick &s, const Pal<C> &p) {
  switch (s.page) {
    case PG_SESS: if (s.tall()) tall_sess<C>(it, s, p); else page_sess<C>(it, s, p); break;
    case PG_CLOCK: page_clock<C>(it, s, p); break;
    default: if (s.tall()) tall_pet<C>(it, s, p); else page_pet<C>(it, s, p); return;
  }
  for (int i = 0; i < s.pages(); i++) it.filled_rectangle((s.tall() ? 30 : 70) + i * 8, s.tall() ? 157 : 77, 3, 3, i == s.page ? p.white : p.dark);
}

template<class C, class D> void st_off(D &it, int x, int y) {
  const Pal<C> p;
  for (int i = 0; i < 3; i++) it.filled_rectangle(x + i, y + 2 - i, 23 - 2 * i, 7 + 2 * i, p.red);  // round corners
  st_text(it, x + 3, y + 2, "OFF", p.white);
}

template<class C, class D> void stick_draw(D &it, const Stick &s) {
  Pal<C> p;
  if (s.offline()) {
    static const uint8_t AT[PG_COUNT][2][2] = {{{134, 66}, {28, 30}}, {{134, 67}, {53, 104}}, {{69, 65}, {28, 114}}};  // landscape, portrait
    if (s.page != PG_CLOCK) { p.white = p.yel = p.grn = p.red = p.org = p.dim; p.dim = C(90, 90, 90); }  // old values in gray
    st_page<C>(it, s, p);
    st_off<C>(it, AT[s.page % PG_COUNT][s.tall()][0], AT[s.page % PG_COUNT][s.tall()][1]);
  } else {
    st_page<C>(it, s, p);
  }
}
