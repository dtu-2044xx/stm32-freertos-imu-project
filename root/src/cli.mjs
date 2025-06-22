const cli = document.getElementById('cli');

cli.addEventListener('keydown', (e) => {
  if (e.key === 'Enter') {
    e.preventDefault();  // Always prevent default newline

    const { value, selectionStart } = cli;

    // Find start of current line
    const lastNL = value.lastIndexOf('\n', selectionStart - 1);
    const start = lastNL + 1;

    // send line to main
    const line = value.substring(start, selectionStart).trim();
    if (line) window.electronAPI.sendCommand(line);

    // Append newline so user can continue typing
    const before = value.slice(0, selectionStart);
    const after = value.slice(selectionStart);
    const newValue = before + '\n' + after;
    cli.value = newValue;

    // Move cursor to the next line
    const pos = selectionStart + 1;
    cli.setSelectionRange(pos, pos);
  }
});