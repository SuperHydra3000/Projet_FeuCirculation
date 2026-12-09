const statusText = document.querySelector("#status");
const lamps = new Map(
  [...document.querySelectorAll("[data-lamp]")].map((lamp) => [lamp.dataset.lamp, lamp]),
);
const signals = {
  N: { red: "NR", yellow: "NJ", green: "NV" },
  S: { red: "SR", yellow: "SJ", green: "SV" },
  E: { red: "ER", yellow: "EJ", green: "EV", arrow: "EF" },
  O: { red: "OR", yellow: "OJ", green: "OV", arrow: "OF" },
};
const pedestrianLamps = { N: "TNF", E: "TEF", S: "TSF", O: "TOF" };
const pendingRequests = new Set();
const pedestrianButtons = [...document.querySelectorAll("[data-ped-button]")];

let selectedPort = null;
let connecting = false;
let reading = false;
let hardwareConnected = false;
let simulationRunning = false;

function showPhase(activeDirections, color, label, arrowDirections = []) {
  document.querySelectorAll(".lamp").forEach((lamp) => lamp.classList.remove("on"));
  for (const [direction, colors] of Object.entries(signals)) {
    if (arrowDirections.includes(direction)) {
      lamps.get(colors.arrow)?.classList.add("on");
      continue;
    }
    const colorToShow = activeDirections.includes(direction) ? color : "red";
    lamps.get(colors[colorToShow])?.classList.add("on");
  }
  statusText.textContent = hardwareConnected ? label : `Test automatique — ${label}`;
}

function showPedestrians(walkingDirections) {
  for (const [direction, lampId] of Object.entries(pedestrianLamps)) {
    const walking = walkingDirections.includes(direction);
    lamps.get(lampId)?.classList.toggle("on", walking);
    document.querySelector(`[data-ped-red="${lampId}"]`)?.classList.toggle("on", !walking);
  }
}

const wait = (milliseconds) => new Promise((resolve) => setTimeout(resolve, milliseconds));

function clearPendingRequests() {
  pendingRequests.clear();
  pedestrianButtons.forEach((button) => button.classList.remove("pending"));
}

pedestrianButtons.forEach((button) => {
  button.addEventListener("click", () => {
    if (!simulationRunning) return;
    const direction = button.dataset.pedButton;
    pendingRequests.add(direction);
    document.querySelectorAll(`[data-ped-button="${direction}"]`).forEach((pairedButton) => pairedButton.classList.add("pending"));
    statusText.textContent = `Test automatique — demande ${direction} en attente du passage sûr`;
  });
});

async function servePedestrianRequests() {
  showPhase([], "red", "Tous les feux voiture sont rouges");
  showPedestrians([]);
  await wait(500);
  if (!simulationRunning) return;

  if (pendingRequests.size === 0) {
    await wait(500);
    return;
  }

  const walkingNow = [...pendingRequests];
  walkingNow.forEach((direction) => pendingRequests.delete(direction));
  pedestrianButtons
    .filter((button) => walkingNow.includes(button.dataset.pedButton))
    .forEach((button) => button.classList.remove("pending"));
  showPedestrians(walkingNow);
  statusText.textContent = `Test automatique — traversée ${walkingNow.join(" et ")} : voitures arrêtées`;
  await wait(3500);
  if (simulationRunning) showPedestrians([]);
}

async function runTestCycle() {
  showPhase([], "red", "Démarrage du cycle");
  showPedestrians([]);
  while (simulationRunning) {
    showPhase(["N", "S"], "green", "Nord–Sud : vert");
    await wait(4000);
    if (!simulationRunning) return;
    showPhase(["N", "S"], "yellow", "Nord–Sud : jaune");
    await wait(1500);
    if (!simulationRunning) return;
    await servePedestrianRequests();
    if (!simulationRunning) return;

    showPhase([], "red", "Flèches de gauche Est–Ouest");
    await wait(300);
    if (!simulationRunning) return;
    showPhase([], "red", "Flèches de gauche Est–Ouest", ["E", "O"]);
    await wait(2000);
    if (!simulationRunning) return;
    showPhase(["E", "O"], "green", "Est–Ouest : vert");
    await wait(4000);
    if (!simulationRunning) return;
    showPhase(["E", "O"], "yellow", "Est–Ouest : jaune");
    await wait(1500);
    if (!simulationRunning) return;
    await servePedestrianRequests();
  }
}

function startTestCycle() {
  if (hardwareConnected || simulationRunning) return;
  simulationRunning = true;
  pedestrianButtons.forEach((button) => { button.disabled = false; });
  runTestCycle();
}

function stopTestCycle() {
  simulationRunning = false;
  clearPendingRequests();
  pedestrianButtons.forEach((button) => { button.disabled = true; });
}

function applyMessage(line) {
  // Protocole envoyé par Led.cpp : LIGHT,OV,1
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
    hardwareConnected = true;
    stopTestCycle();
    reading = true;
    statusText.textContent = "Carte connectée — affichage des états reçus";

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
    statusText.textContent = `Connexion interrompue : ${error.message}.`;
  } finally {
    connecting = false;
    reading = false;
    hardwareConnected = false;
    if (port.readable) {
      try { await port.close(); } catch { /* Le port peut déjà avoir été débranché. */ }
    }
    startTestCycle();
  }
}

startTestCycle();

if ("serial" in navigator) {
  navigator.serial.getPorts().then((ports) => {
    if (ports.length === 1) {
      readBoard(ports[0]);
    } else if (ports.length > 1) {
      statusText.textContent = "Test automatique actif — plusieurs ports autorisés, connexion carte non choisie.";
    }
  }).catch((error) => {
    statusText.textContent = `Test automatique actif — recherche série impossible : ${error.message}`;
  });

  navigator.serial.addEventListener("connect", ({ port }) => {
    if (selectedPort && sameBoard(port, selectedPort) && !connecting && !reading) {
      statusText.textContent = "Carte détectée, reconnexion…";
      setTimeout(() => readBoard(port), 500);
    }
  });

  navigator.serial.addEventListener("disconnect", ({ port }) => {
    if (selectedPort && sameBoard(port, selectedPort)) {
      statusText.textContent = "Carte débranchée — retour au cycle de test.";
    }
  });
}
