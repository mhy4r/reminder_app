document.getElementById("editTaskForm").addEventListener("submit", function (event) {
  const date = document.getElementById("date").value.trim();
  const time = document.getElementById("time").value.trim();
  const title = document.getElementById("title").value.trim();
  const description = document.getElementById("description").value.trim();

  if (!date && !time && !title && !description) {
    event.preventDefault();
    document.getElementById("editResponse").innerText =
      "At least one optional field (date, time, title, description) must be provided.";
  }
});
