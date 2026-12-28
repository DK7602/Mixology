# Read a remote zip through HTTP range requests (only the parts asked for are downloaded).
import io, ssl, urllib.request, zipfile, sys
CTX = ssl.create_default_context(cafile="/root/.ccr/ca-bundle.crt")
class HttpFile(io.RawIOBase):
    def __init__(self, url):
        self.url, self.pos = url, 0
        req = urllib.request.Request(url, headers={"Range": "bytes=0-0"})
        with urllib.request.urlopen(req, context=CTX, timeout=120) as r:
            self.size = int(r.headers["Content-Range"].split("/")[1])
    def seekable(self): return True
    def readable(self): return True
    def tell(self): return self.pos
    def seek(self, off, whence=0):
        self.pos = off if whence == 0 else (self.pos + off if whence == 1 else self.size + off)
        return self.pos
    def readinto(self, b):
        n = min(len(b), self.size - self.pos)
        if n <= 0: return 0
        for attempt in range(6):
            try:
                req = urllib.request.Request(self.url, headers={"Range": f"bytes={self.pos}-{self.pos + n - 1}"})
                with urllib.request.urlopen(req, context=CTX, timeout=300) as r:
                    data = r.read()
                break
            except Exception as e:
                if attempt == 5: raise
                import time; time.sleep(2 * (attempt + 1))
        b[:len(data)] = data
        self.pos += len(data)
        return len(data)
def open_zip(url, buf=16 << 20):
    return zipfile.ZipFile(io.BufferedReader(HttpFile(url), buffer_size=buf))
if __name__ == "__main__":
    z = open_zip(open(sys.argv[1]).read().strip(), buf=1 << 20)
    infos = z.infolist()
    print(len(infos), "entries", file=sys.stderr)
    with open(sys.argv[2], "w") as f:
        for i in infos:
            f.write(f"{i.filename}\t{i.file_size}\t{i.compress_size}\t{i.compress_type}\t{i.header_offset}\n")
