const vscode = require("vscode");

const RELOAD = "Reload";

function findInstalled(bytes, id) {
  try {
    const entry = JSON.parse(new TextDecoder().decode(bytes)).find((e) => e.identifier?.id?.toLowerCase() === id.toLowerCase());
    return entry && { version: entry.version, installedAt: entry.metadata?.installedTimestamp };
  } catch {
    // 書き込みの途中で読んだときは、次の変更で読み直す
    return undefined;
  }
}

exports.activate = ({ extension, subscriptions }) => {
  const folder = vscode.Uri.joinPath(extension.extensionUri, "..");
  const list = vscode.Uri.joinPath(folder, "extensions.json");
  let running = { version: extension.packageJSON.version, installedAt: undefined };

  const check = async () => {
    const bytes = await vscode.workspace.fs.readFile(list).then((found) => found, () => undefined);
    const now = bytes && findInstalled(bytes, extension.id);
    if (!now) return;

    // 同じ版を入れ直したときは、入れた時刻だけが変わる
    const replaced = now.version !== running.version || (running.installedAt !== undefined && now.installedAt !== running.installedAt);
    running = now;
    if (!replaced) return;

    const answer = await vscode.window.showInformationMessage(`Ankyo ${now.version} is installed. Reload to apply it.`, RELOAD);
    if (answer === RELOAD) await vscode.commands.executeCommand("workbench.action.reloadWindow");
  };

  const watcher = vscode.workspace.createFileSystemWatcher(new vscode.RelativePattern(folder, "extensions.json"));
  subscriptions.push(watcher, watcher.onDidChange(check), watcher.onDidCreate(check));
  void check();
};
