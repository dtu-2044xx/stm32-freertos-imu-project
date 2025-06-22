import * as zmq from 'zeromq';

let sock;

export function setupConnection() {
    console.log('connecting to hello world server...');
    sock = new zmq.Pair();
    sock.connect('tcp://localhost:5555');
    console.log('Bound to port 5555');
}

export async function receiveMessage(mainWindow) {
    for await (const [hdrBuf, payload] of sock) {
        try{

            const header = hdrBuf.toString();
            if (header === "quaternion") {
                const quat = new Float32Array(payload.buffer, 0, 4);
                // console.log('Received a quaternion:', quat);
                
                mainWindow.webContents.send('update-quaternion', quat)
                
                
            } else if (header === "command") {
                console.log('Received a command:', payload.toString())
            }
        } catch(err){
            console.error('Error processing message:', err);

        }
    }
}

export async function sendCommand(cmd) {
    await sock.send("command");
    await sock.send(cmd);
}

export async function testSocket(mainWindow) {
    
    setInterval(() => {
        sendCommand()
    }, 5000);

    receiveMessage(mainWindow).catch(err => {
        console.error('Fatal receiveMessage error:', err);
    });

    process.on('SIGINT', function() {
        sock.close()
    });
}