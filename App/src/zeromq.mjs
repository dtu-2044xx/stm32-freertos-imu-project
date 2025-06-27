import { app } from 'electron'
import * as zmq from 'zeromq';

let sock;
let mainWindow;

export function setupConnection(mWindow) {
    mainWindow = mWindow;
    console.log('Connecting...');
    sock = new zmq.Pair();
    sock.connect('tcp://localhost:5555');
    console.log('Bound to port 5555');
    return sock;
}

export async function receiveMessage() {
    for await (const [hdrBuf, payload] of sock) {
        const header = hdrBuf.toString();
        switch (header) {
            case 'quaternion':
                const quat = new Float32Array(payload.buffer, 0, 4);
                mainWindow.webContents.send('update-quaternion', quat);
                break;

            case 'command':
                console.log('Received a command:', payload.toString())
                break;

            default:
                console.log('Received some other type of data');
        }
    }
}

export async function sendCommand(cmd) {
    await sock.send("command");
    await sock.send(cmd);
}

app.on('before-quit', () => {
    if (sock) {
        sock.close();
    }
})