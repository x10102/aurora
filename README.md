# Aurora Application Server

A text-based application server, similar in spirit to an old-school BBS.

## What?
A web framework without a web browser. Built for terminal based client-server apps. Aurora handles (or will handle, eventually) networking, UI rendering, authentication, etc. You write your server logic as a module, the client is universal.

## Working?
Not yet, probably for quite a bit longer

## AI?
No. I like writing code.

## Build?
Clone, `cmake`, `make`, `aurora-server <definition file>` to start server, `aurora-client` to connect.
Needs C++23, or at least what CLang supports of it

## What is a definition file?
It's not working yet bro I told you, read the code and figure it out.

## TODO
- [X] Connection UI
- [X] Client-server connection, pack, unpack and render GUI trees
- [ ] Write a proper README
- [ ] Support all UI elements that FTXUI can handle
    - [X] Basic alignment, flexboxes
    - [X] Simple text
    - [ ] All sorts of text styles, colors and borders
    - [ ] Forms
    - [ ] Progress bars
    - [ ] Images
    - [ ] Hyperlinks
    - [ ] Audio
    - [ ] Tables 
- [ ] File downloads
- [ ] Navigate between pages
- [ ] Server sessions and user authentication
- [ ] Handle errors and edge cases gracefully
- [ ] Ditch JSON for page definition, use subset of HTML or custom markup, send using MsgPack
- [ ] Client-side LUA scripts
- [ ] Server-side LUA API or C++ module system
- [ ] Make internet good
