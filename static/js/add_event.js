document.addEventListener('DOMContentLoaded', () => {
  const form = document.getElementById('add-event-form');
  const eventTypeSelect = form.event_type;
  const periodicTypeSelect = form.periodic_type;

  function showOnly(selector, value, attr = 'data-type') {
    document.querySelectorAll(selector).forEach(el => {
      el.hidden = el.getAttribute(attr) !== value;
    });
  }

  eventTypeSelect.addEventListener('change', () => {
    showOnly('.event-fields', eventTypeSelect.value);
  });

  if (periodicTypeSelect) {
    periodicTypeSelect.addEventListener('change', () => {
      showOnly('.periodic-fields', periodicTypeSelect.value, 'data-periodic');
    });
  }

  document.querySelectorAll('.date-input').forEach(input => {
    input.addEventListener('blur', () => {
      const v = input.value.trim();
      if (!v) return;
      const parts = v.split(/[-\/]/);
      if (parts.length === 3) {
        let [y, m, d] = parts;
        m = m.padStart(2, '0');
        d = d.padStart(2, '0');
        input.value = `${y}/${m}/${d}`;
      }
    });
  });

  form.addEventListener('submit', async e => {
    e.preventDefault();
    const type = form.event_type.value;
    const payload = { event_type: type };

    try {
      if (type === 'normal') {
        const section = form.querySelector('.event-fields[data-type="normal"]');
        payload.date = section.querySelector('[name="date"]').value;
        payload.start_time = section.querySelector('[name="start_time"]').value;
        payload.duration = section.querySelector('[name="duration"]').value;
        payload.title = section.querySelector('[name="title"]').value;
        payload.description = section.querySelector('[name="description"]').value || '';
      }

      else if (type === 'join') {
        const section = form.querySelector('.event-fields[data-type="join"]');
        payload.guests = section.querySelector('[name="guests"]').value;
        payload.date = section.querySelector('[name="date"]').value;
        payload.start_hour = section.querySelector('[name="start_hour"]').value;
        payload.end_hour = section.querySelector('[name="end_hour"]').value;
        payload.title = section.querySelector('[name="title"]').value;
        payload.description = section.querySelector('[name="description"]').value || '';
      }

      else if (type === 'periodic') {
        const periodicType = form.periodic_type.value;
        payload.periodic_type = periodicType;
        const section = form.querySelector(`.periodic-fields[data-periodic="${periodicType}"]`);
        payload.start_date = section.querySelector('[name="start_date"]').value;
        payload.end_date = section.querySelector('[name="end_date"]').value;
        payload.start_time = section.querySelector('[name="start_time"]').value;
        payload.duration = section.querySelector('[name="duration"]').value;
        payload.title = section.querySelector('[name="title"]').value;
        payload.description = section.querySelector('[name="description"]')?.value || '';

        if (periodicType === 'Weekly') {
          const weekdayEls = section.querySelectorAll('input[name="weekdays"]:checked');
          payload.weekdays = Array.from(weekdayEls).map(el => el.value).join(',');
        }

        if (periodicType === 'Monthly') {
          payload.day_of_month = section.querySelector('[name="day_of_month"]').value;
        }
      }

      await apiPost('/add_event', payload);
      window.location.href = 'main';
    } catch (err) {
      alert(err.message || 'Failed to create event.');
    }
  });

  document.getElementById('btn-toggle-theme')?.addEventListener('click', () =>
    document.documentElement.classList.toggle('dark')
  );

  document.getElementById('btn-logout')?.addEventListener('click', () =>
    fetch('/logout', { method: 'POST', credentials: 'include' }).then(() => location.href = 'login.html')
  );
});
