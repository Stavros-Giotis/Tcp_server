# Basic TCP Server in C

A simple TCP server written in C using POSIX sockets.

It listens on port **8080** and serves:
- `index.html` when visiting `/`
- `image.png` when requesting `/image.png`
- A 404 response for anything else.

### Run
```bash
gcc server.c -o server
./server
```

Then open `http://localhost:8080` in your browser.
