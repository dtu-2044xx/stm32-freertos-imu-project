const { SerialPort } = require('serialport')
const { app, BrowserWindow } = require('electron')

const port = new SerialPort({
  path: '/dev/tty.usbmodem2103', // /dev/ttyACM0
  baudRate: 115200
});

port.on('data', (data) => {
  console.log('Received:', data.toString());
});


const createWindow = () => {
  const win = new BrowserWindow({width: 800, height: 600})
  win.loadFile('index.html')
}

app.whenReady().then(() => {
  createWindow()
})

app.on('window-all-closed', () => {
  app.quit()
})

