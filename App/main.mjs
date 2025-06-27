import { app, BrowserWindow, ipcMain } from 'electron';
import path from 'path'
import { fileURLToPath } from 'url';
import { setupConnection, receiveMessage, sendCommand } from './src/zeromq.mjs';
import { spawn } from 'child_process';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const preloadPath = path.join(__dirname, './src/preload.mjs');

let mainWindow;
let PC_Client;

function createWindow() {
    mainWindow = new BrowserWindow({
        width: 600,
        height: 400,
        minWidth: 250,
        minHeight: 200,
        webPreferences: {
            preload: preloadPath,
            contextIsolation: true,
            sandbox: false,
        },
    });
    mainWindow.loadFile('index.html');
}

function startPCClient() {
    const cPath = '../build/PC-Client'

    PC_Client = spawn(cPath);

    PC_Client.on('spawn', () => {
        console.log('Successfully spawned PC-Client');
    });

    PC_Client.on('error', (err) => {
        console.log('Failed to spawn PC-Client');
    })

    PC_Client.on('close', (code) => {
        console.log(`PC-Client exited with code ${code}`);
    });

    PC_Client.stdout.on('data', (data) => {
        console.log(`PC-Client: ${data}`);
    });

    PC_Client.stderr.on('data', (err) => {
        console.error(`PC-Client: ${err}`);
    });
}

function stopPCClient() {
    if (PC_Client && !PC_Client.killed) {
        PC_Client.kill();
        console.log('PC-Client terminated');
    }
}


app.whenReady().then(() => {
    createWindow();
    startPCClient();
    setupConnection(mainWindow);
    receiveMessage();
    console.log('Electron app is ready');
});

ipcMain.on('send-command', (_event, cmd) => {
    sendCommand(cmd)
})

ipcMain.on('restart-pc-client', () => {
    stopPCClient();
    setTimeout(startPCClient, 300);
})

ipcMain.on('preload-loaded', (event, message) => {
    console.log(`[MAIN PROCESS] Message from preload.mjs: ${message}`);
});

app.on('window-all-closed', () => {
    app.quit();
});

app.on('before-quit', () => {
    stopPCClient();
});


