// Auteur :
// Charledmon Tremblay

const statusText = document.querySelector("#status");
const lamps = new Map(
  [...document.querySelectorAll("[data-lamp]")].map((lamp) => [lamp.dataset.lamp, lamp]),
);

let selectedPort = null;
let connecting = false;
let reading = false;

function applyMessage(line) {
  // Protocole des tâches de la carte : LIGHT,nom,0|1
  const [type, name, value] = line.trim().split(",");
  if (type !== "LIGHT" || !lamps.has(name)) return;
  const isOn = value === "1";
  lamps.get(name).classList.toggle("on", isOn);
  const pedestrianRed = document.querySelector(`[data-ped-red="${name}"]`);
  if (pedestrianRed) pedestrianRed.classList.toggle("on", !isOn);
}

function sameBoard(portA, portB) {
  if (portA === portB) return true;
  const a = portA.getInfo();
  const b = portB.getInfo();
  return a.usbVendorId === b.usbVendorId && a.usbProductId === b.usbProductId
    && a.usbVendorId !== undefined && a.usbProductId !== undefined;
}

async function readBoard(port) {
  if (connecting || reading) return;
  connecting = true;
  selectedPort = port;
  statusText.textContent = "Connexion à la carte…";

  try {
    if (!port.readable) await port.open({ baudRate: 115200 });
    connecting = false;
    reading = true;
    statusText.textContent = "Carte connectée — affichage des états des tâches";

    const reader = port.readable.getReader();
    const decoder = new TextDecoder();
    let pending = "";
    try {
      while (true) {
        const { value, done } = await reader.read();
        if (done) break;
        pending += decoder.decode(value, { stream: true });
        const lines = pending.split(/\r?\n/);
        pending = lines.pop() ?? "";
        lines.forEach(applyMessage);
      }
    } finally {
      reader.releaseLock();
    }
  } catch (error) {
    statusText.textContent = `Connexion interrompue : ${error.message}. Rebranche la carte.`;
  } finally {
    connecting = false;
    reading = false;
    if (port.readable) {
      try { await port.close(); } catch { /* Le port peut déjà avoir été débranché. */ }
    }
  }
}

if ("serial" in navigator) {
  // Reconnexion automatique aux cartes déjà autorisées dans le navigateur.
  navigator.serial.getPorts().then((ports) => {
    if (ports.length === 1) {
      readBoard(ports[0]);
    } else if (ports.length > 1) {
      statusText.textContent = "Plusieurs ports autorisés : autorise seulement le port de la carte.";
    } else {
      statusText.textContent = "En attente de la carte : autorise son port série dans le navigateur.";
    }
  }).catch((error) => {
    statusText.textContent = `Recherche de la carte impossible : ${error.message}`;
  });

  navigator.serial.addEventListener("connect", ({ port }) => {
    if (selectedPort && sameBoard(port, selectedPort) && !connecting && !reading) {
      statusText.textContent = "Carte détectée, reconnexion…";
      setTimeout(() => readBoard(port), 500);
    }
  });

  navigator.serial.addEventListener("disconnect", ({ port }) => {
    if (selectedPort && sameBoard(port, selectedPort)) {
      statusText.textContent = "Carte débranchée — attente de sa reconnexion…";
    }
  });
} else {
  statusText.textContent = "Web Serial indisponible : ouvre la page dans Chrome ou Edge.";
}