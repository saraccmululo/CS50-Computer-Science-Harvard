//RELATE TO WEEK 9 BIRTHDAYS PROBLEM SET: Alternative to delete a birthday entry from the db using JS
<script>
document.addEventListener("DOMContentLoaded", () => {
  const buttons = document.querySelectorAll(".delete-btn");

  buttons.forEach((button) => {
    button.addEventListener("click", async () => {
      const birthdayId = button.dataset.id;

      // Send a POST request to delete the birthday
      const response = await fetch("/delete", {
        method: "POST",
        headers: {
          "Content-Type": "application/json",
        },
        body: JSON.stringify({ birthday_id: birthdayId }),
      });

      if (response.ok) {
        // Remove the row from the table without reloading
        const row = document.getElementById(`birthday-${birthdayId}`);
        if (row) {
          row.remove();
        }
      } else {
        alert("Failed to delete birthday.");
      }
    });
  });
});
</script>
