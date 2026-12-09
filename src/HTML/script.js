// Auteur :
// Charledmon Tremblay

import { applyLightMessage } from "./lights.js";

const statusText = document.querySelector("#status");
let selectedPort = null;
let connecting = false;
let reading = false;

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
    statusText.textContent = "Carte connectée — affichage des changements envoyés par les tâches";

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
        lines.forEach(applyLightMessage);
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
