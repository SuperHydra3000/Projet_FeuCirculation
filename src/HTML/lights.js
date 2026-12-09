// Gestion de l'affichage des lumières dans la page.
// Les noms ci-dessous doivent correspondre aux noms envoyés par la carte.
const LIGHTS = {
  messageType: "LIGHT",
  onValue: "1",
  onClass: "on",
  lampSelector: "[data-lamp]",
  pedestrianRedSelector: (name) => `[data-ped-red="${name}"]`,
};

const lamps = new Map(
  [...document.querySelectorAll(LIGHTS.lampSelector)].map((lamp) => [lamp.dataset.lamp, lamp]),
);

/** Reçoit le signal LIGHT envoyé par les tâches via Led::on() et Led::off(). */
export function applyLightMessage(line) {
  const [type, name, value] = line.trim().split(",");
  const lamp = lamps.get(name);
  if (type !== LIGHTS.messageType || !lamp) return;

  const isOn = value === LIGHTS.onValue;
  lamp.classList.toggle(LIGHTS.onClass, isOn);

  // Le voyant rouge piéton fonctionne à l'inverse du voyant vert.
  const pedestrianRed = document.querySelector(LIGHTS.pedestrianRedSelector(name));
  if (pedestrianRed) pedestrianRed.classList.toggle(LIGHTS.onClass, !isOn);
}
