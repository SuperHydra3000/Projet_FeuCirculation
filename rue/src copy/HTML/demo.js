const status = document.querySelector("#status");
const signals = {
  N: { red: "NR", yellow: "NJ", green: "NV" },
  S: { red: "SR", yellow: "SJ", green: "SV" },
  E: { red: "ER", yellow: "EJ", green: "EV", arrow: "EF" },
  O: { red: "OR", yellow: "OJ", green: "OV", arrow: "OF" },
};
const pedestrianLamps = { N: "TNF", E: "TEF", S: "TSF", O: "TOF" };
const pendingRequests = new Set();

function showPhase(activeDirections, color, label, arrowDirections = []) {
  document.querySelectorAll(".lamp").forEach((lamp) => lamp.classList.remove("on"));
  for (const [direction, colors] of Object.entries(signals)) {
    if (arrowDirections.includes(direction)) {
      document.querySelector(`[data-lamp="${colors.arrow}"]`).classList.add("on");
      continue;
    }
    const colorToShow = activeDirections.includes(direction) ? color : "red";
    document.querySelector(`[data-lamp="${colors[colorToShow]}"]`).classList.add("on");
  }
  status.textContent = label;
}

const wait = (milliseconds) => new Promise((resolve) => setTimeout(resolve, milliseconds));

function showPedestrians(walkingDirections) {
  for (const [direction, lampId] of Object.entries(pedestrianLamps)) {
    const walking = walkingDirections.includes(direction);
    document.querySelector(`[data-ped-green="${lampId}"]`).classList.toggle("on", walking);
    document.querySelector(`[data-ped-red="${lampId}"]`).classList.toggle("on", !walking);
  }
}

document.querySelectorAll("[data-ped-button]").forEach((button) => {
  button.addEventListener("click", () => {
    const direction = button.dataset.pedButton;
    pendingRequests.add(direction);
    document.querySelectorAll(`[data-ped-button="${direction}"]`).forEach((pairedButton) => pairedButton.classList.add("pending"));
    status.textContent = `Demande piétonne ${direction} enregistrée — attente du passage sûr`;
  });
});

async function servePedestrianRequests() {
  showPhase([], "red", "Tous les feux voiture sont rouges");
  showPedestrians([]);
  await wait(500);

  if (pendingRequests.size === 0) {
    await wait(500);
    return;
  }

  const walkingNow = [...pendingRequests];
  walkingNow.forEach((direction) => {
    pendingRequests.delete(direction);
    document.querySelectorAll(`[data-ped-button="${direction}"]`).forEach((button) => button.classList.remove("pending"));
  });
  showPedestrians(walkingNow);
  status.textContent = `Passage piéton ${walkingNow.join(" et ")} — voitures arrêtées`;
  await wait(3500);
  showPedestrians([]);
}

async function cycle() {
  showPhase([], "red", "Tous les feux voiture sont rouges");
  showPedestrians([]);
  while (true) {
    showPhase(["N", "S"], "green", "Nord–Sud : vert");
    await wait(4000);
    showPhase(["N", "S"], "yellow", "Nord–Sud : jaune");
    await wait(1500);
    await servePedestrianRequests();

    showPhase([], "red", "Flèches de gauche Est–Ouest");
    await wait(300);
    showPhase([], "red", "Flèches de gauche Est–Ouest", ["E", "O"]);
    await wait(2000);
    showPhase(["E", "O"], "green", "Est–Ouest : vert");
    await wait(4000);
    showPhase(["E", "O"], "yellow", "Est–Ouest : jaune");
    await wait(1500);
    await servePedestrianRequests();
  }
}

cycle();
