const eventType = document.getElementById("eventType");
const freqType = document.getElementById("frequencyType");

eventType.addEventListener("change", () => {
  document.querySelectorAll(".event-fields").forEach(e => e.classList.add("hidden"));
  if (eventType.value === "normal") document.getElementById("normalFields").classList.remove("hidden");
  if (eventType.value === "join") document.getElementById("joinFields").classList.remove("hidden");
  if (eventType.value === "periodic") document.getElementById("periodicFields").classList.remove("hidden");
});

freqType.addEventListener("change", () => {
  document.querySelectorAll(".periodic-sub").forEach(e => e.classList.add("hidden"));
  if (freqType.value === "Daily") document.getElementById("dailyFields").classList.remove("hidden");
  if (freqType.value === "Weekly") document.getElementById("weeklyFields").classList.remove("hidden");
  if (freqType.value === "Monthly") document.getElementById("monthlyFields").classList.remove("hidden");
});
