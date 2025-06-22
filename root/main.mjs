import { app, BrowserWindow, ipcMain } from 'electron';
import path from 'path'
import { fileURLToPath } from 'url';
import { setupConnection, receiveMessage, sendCommand } from './src/zeromq.mjs';


const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const preloadPath = path.join(__dirname, './src/preload.mjs');

let mainWindow;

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
        }
    });

    mainWindow.loadFile('index.html');
}

app.whenReady().then(() => {
    createWindow();

    setupConnection();
    receiveMessage(mainWindow);
    // testSocket(mainWindow);
    console.log('Electron app is ready');
});

ipcMain.on('send-command', (_event, cmd) => {
    sendCommand(cmd)
})

ipcMain.on('preload-loaded', (event, message) => {
    console.log(`[MAIN PROCESS] Message from preload.mjs: ${message}`);
});

app.on('window-all-closed', () => {
    app.quit();
});


