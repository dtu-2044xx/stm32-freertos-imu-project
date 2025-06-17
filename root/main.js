require('electron-reload')(__dirname, {
  electron: require(`${__dirname}/node_modules/electron`)
});
const { SerialPort } = require('serialport')
const { ReadlineParser } = require('@serialport/parser-readline')
const { app, BrowserWindow } = require('electron')
const { ipcMain } = require('electron')
const path = require('path')

let mainWindow

const createWindow = () => {
  mainWindow = new BrowserWindow({
    width: 800, 
    height: 600,
    webPreferences: {
      preload: path.join(__dirname, 'preload.js')
    }
  })
  mainWindow.loadFile('index.html')

  SerialPort.list().then(ports => {
    const target = ports.find(p => 
      p.path?.includes('tty.usbmodem') ||
      p.path?.includes('ttyACM') ||
      p.path?.includes('COM') ||
      p.manufacturer?.includes('STM')
    )
    
    if (!target) {
      console.error('No serial device found')
      return
    }

    console.log('Opening serial port:', target.path)
    
    const port = new SerialPort({
      path: target.path,
      baudRate: 115200
    })

    const parser = port.pipe(new ReadlineParser({ delimiter: '\n' }))

    parser.on('data', line => {
      console.log('Serial:', line)
      mainWindow.webContents.send('serial-data', line)
    })
    
    port.on('error', err => console.error('Serial error', err))

  })
}

app.whenReady().then(() => {
  createWindow()
})
app.on('window-all-closed', () => {
  app.quit()
})

