(() => {
  const STORAGE_KEY = "ist_hospital_system_state_v1";

  const INITIAL_DOCTORS = [
    { id: 1001, name: "Dr. Samy Abdullah", spec: "ENT" },
    { id: 1002, name: "Dr. Nagwa Alaa", spec: "ENT" },
    { id: 1003, name: "Dr. Waqas ul hassan", spec: "ENT" },
    { id: 1004, name: "Dr. Nelly Maged", spec: "Dermatology" },
    { id: 1005, name: "Dr. Natallie Mina", spec: "Dermatology" },
    { id: 1006, name: "Dr. Louay Salah", spec: "Dermatology" },
    { id: 1007, name: "Dr. Sherif Mahmoud", spec: "Cardiology" },
    { id: 1008, name: "Dr. Hossam Yasser", spec: "Cardiology" },
  ];

  const INITIAL_PATIENTS = [
    { id: "P-101", name: "Basma", age: 20, insurance: "AXA", records: [] },
    { id: "P-102", name: "Adam", age: 19, insurance: "AXA", records: [] },
    { id: "P-103", name: "Mai", age: 19, insurance: "Allianz", records: [] },
    { id: "P-104", name: "Zeyad waleed", age: 21, insurance: "Allianz", records: [] },
  ];

  const DAYS = ["Friday", "Saturday", "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday"];

  const CLINIC_PRICES = {
    ENT: 500,
    Dermatology: 600,
    Cardiology: 1000,
  };

  const INSURANCE_RATES = {
    None: 0.0,
    AXA: 0.80,
    Metlife: 0.70,
    Allianz: 0.90,
  };

  function buildInitialSchedule(doctors) {
    const schedule = {};
    DAYS.forEach((day) => {
      schedule[day] = [];
    });
    const docCount = doctors.length;
    if (docCount > 0) {
      for (let i = 0; i < docCount; i++) {
        for (let d = 0; d < DAYS.length; d++) {
          if (
            d % docCount === i % docCount ||
            (d + 2) % docCount === i % docCount ||
            (d + 4) % docCount === i % docCount
          ) {
            schedule[DAYS[d]].push(doctors[i].id);
          }
        }
      }
      DAYS.forEach((day) => {
        if (schedule[day].length === 0) {
          schedule[day].push(doctors[0].id);
        }
      });
    }
    return schedule;
  }

  function createDefaultState() {
    return {
      doctors: INITIAL_DOCTORS.map((d) => ({ ...d })),
      patients: INITIAL_PATIENTS.map((p) => ({ ...p, records: [] })),
      appointments: [],
      bills: [],
      billCounter: 1,
      recCounter: 200,
      schedule: buildInitialSchedule(INITIAL_DOCTORS),
    };
  }

  function loadState() {
    try {
      const raw = localStorage.getItem(STORAGE_KEY);
      if (!raw) return createDefaultState();
      const parsed = JSON.parse(raw);
      return {
        ...createDefaultState(),
        ...parsed,
      };
    } catch {
      return createDefaultState();
    }
  }

  let state = loadState();
  let selectedPatientIndex = -1;

  function saveState() {
    try {
      localStorage.setItem(STORAGE_KEY, JSON.stringify(state));
    } catch {
      // Ignore storage quota errors in restricted browsers.
    }
  }

  function todayIso() {
    const now = new Date();
    const y = now.getFullYear();
    const m = String(now.getMonth() + 1).padStart(2, "0");
    const d = String(now.getDate()).padStart(2, "0");
    return `${y}-${m}-${d}`;
  }

  function formatTime12h(hhmm) {
    if (!hhmm || !hhmm.includes(":")) return "09:00 AM";
    const [hStr, mStr] = hhmm.split(":");
    let h = parseInt(hStr, 10);
    const suffix = h >= 12 ? "PM" : "AM";
    h = h % 12 || 12;
    return `${String(h).padStart(2, "0")}:${mStr} ${suffix}`;
  }

  function escapeHtml(str) {
    return String(str)
      .replaceAll("&", "&amp;")
      .replaceAll("<", "&lt;")
      .replaceAll(">", "&gt;")
      .replaceAll('"', "&quot;")
      .replaceAll("'", "&#39;");
  }

  function statusBadgeHtml(status) {
    const cls =
      status === "Completed"
        ? "badge-completed"
        : status === "Cancelled"
        ? "badge-cancelled"
        : "badge-scheduled";
    return `<span class="badge ${cls}">${escapeHtml(status)}</span>`;
  }

  function specBadgeHtml(spec) {
    const cls =
      spec === "Cardiology"
        ? "badge-cardiology"
        : spec === "ENT"
        ? "badge-ent"
        : spec === "Dermatology"
        ? "badge-dermatology"
        : "badge-default";
    return `<span class="badge ${cls}">${escapeHtml(spec)}</span>`;
  }

  // Alert dialog
  const alertOverlay = document.getElementById("alertOverlay");
  const alertTitle = document.getElementById("alertTitle");
  const alertMessage = document.getElementById("alertMessage");
  document.getElementById("alertOkBtn").addEventListener("click", () => {
    alertOverlay.classList.add("hidden");
  });

  function showAlert(title, message) {
    alertTitle.textContent = title;
    alertMessage.textContent = message;
    alertOverlay.classList.remove("hidden");
  }

  // Modal dialog
  const modalOverlay = document.getElementById("modalOverlay");
  const modalTitle = document.getElementById("modalTitle");
  const modalBody = document.getElementById("modalBody");

  function openModal(title, htmlContent, onMount) {
    modalTitle.textContent = title;
    modalBody.innerHTML = htmlContent;
    modalOverlay.classList.remove("hidden");
    if (onMount) onMount(closeModal);
  }

  function closeModal() {
    modalOverlay.classList.add("hidden");
    modalBody.innerHTML = "";
  }

  modalOverlay.addEventListener("click", (e) => {
    if (e.target === modalOverlay) closeModal();
  });

  // Navigation
  const navButtons = document.querySelectorAll(".nav-btn");
  const pages = document.querySelectorAll(".page");

  function switchPage(pageName) {
    navButtons.forEach((b) => b.classList.toggle("active", b.dataset.page === pageName));
    pages.forEach((p) => p.classList.toggle("active", p.id === `page-${pageName}`));
    if (pageName === "dashboard") renderDashboard();
    if (pageName === "appointments") renderAppointments();
    if (pageName === "patients") renderPatients();
    if (pageName === "financial") renderFinancial();
    if (pageName === "schedule") renderSchedule();
  }

  navButtons.forEach((btn) => {
    btn.addEventListener("click", () => switchPage(btn.dataset.page));
  });

  document.getElementById("qaBookBtn").addEventListener("click", () => switchPage("appointments"));
  document.getElementById("qaBillBtn").addEventListener("click", () => switchPage("financial"));

  document.getElementById("resetDemoBtn").addEventListener("click", () => {
    localStorage.removeItem(STORAGE_KEY);
    state = createDefaultState();
    selectedPatientIndex = -1;
    saveState();
    renderAll();
    showAlert("Reset", "Demo data has been restored.");
  });

  // ---------------- Dashboard ----------------
  function renderDashboard() {
    const today = todayIso();
    const todayAppts = state.appointments.filter((a) => a.date === today);
    const totalRevenue = state.bills.reduce(
      (sum, b) => sum + b.totalAmount + b.insuranceCoverage,
      0
    );

    document.getElementById("dashTotalPatients").textContent = String(state.patients.length);
    document.getElementById("dashTodayAppts").textContent = String(todayAppts.length);
    document.getElementById("dashRevenue").textContent = String(Math.round(totalRevenue));
    document.getElementById("dashDoctorsCount").textContent = String(state.doctors.length);

    const tbody = document.getElementById("dashApptBody");
    if (todayAppts.length === 0) {
      tbody.innerHTML = `<tr><td colspan="5" class="empty-row">No appointments booked for today yet.</td></tr>`;
      return;
    }
    tbody.innerHTML = todayAppts
      .map(
        (a) => `
      <tr>
        <td>${escapeHtml(a.patientName)}</td>
        <td>${escapeHtml(a.doctorName)}</td>
        <td>${escapeHtml(a.clinicName)}</td>
        <td>${escapeHtml(a.time)}</td>
        <td>${statusBadgeHtml(a.status)}</td>
      </tr>`
      )
      .join("");
  }

  // ---------------- Appointments ----------------
  const apptPatientName = document.getElementById("apptPatientName");
  const apptDoctor = document.getElementById("apptDoctor");
  const apptDate = document.getElementById("apptDate");
  const apptTime = document.getElementById("apptTime");
  const apptClinic = document.getElementById("apptClinic");
  const availBanner = document.getElementById("availabilityBanner");

  apptDate.value = todayIso();

  function populateDoctorSelect() {
    const prev = apptDoctor.value;
    apptDoctor.innerHTML = `<option value="">-- Select a doctor --</option>`;
    state.doctors.forEach((doc, idx) => {
      const opt = document.createElement("option");
      opt.value = String(idx);
      opt.textContent = `[${doc.id}] ${doc.name} (${doc.spec})`;
      apptDoctor.appendChild(opt);
    });
    if (prev !== "" && Number(prev) < state.doctors.length) {
      apptDoctor.value = prev;
    }
  }

  function isDoctorBusy(docName, formattedTime) {
    return state.appointments.some(
      (a) => a.doctorName === docName && a.time === formattedTime
    );
  }

  apptDoctor.addEventListener("change", () => {
    const idx = apptDoctor.value;
    if (idx === "") {
      apptClinic.value = "";
    } else {
      apptClinic.value = state.doctors[Number(idx)].spec;
    }
    availBanner.classList.add("hidden");
    renderDoctorAppointments();
  });

  document.getElementById("checkAvailBtn").addEventListener("click", () => {
    if (apptDoctor.value === "") {
      showAlert("Select Doctor", "Please select a doctor first.");
      return;
    }
    const doc = state.doctors[Number(apptDoctor.value)];
    const timeStr = formatTime12h(apptTime.value);
    const busy = isDoctorBusy(doc.name, timeStr);
    availBanner.classList.remove("hidden", "ok", "busy");
    if (busy) {
      availBanner.classList.add("busy");
      availBanner.textContent = "✗  This time slot is already booked for this doctor";
    } else {
      availBanner.classList.add("ok");
      availBanner.textContent = "✓  Time slot is available — ready to book";
    }
  });

  document.getElementById("confirmBookingBtn").addEventListener("click", () => {
    const patient = apptPatientName.value.trim();
    if (!patient) {
      showAlert("Missing Info", "Please enter a patient name.");
      return;
    }
    if (apptDoctor.value === "") {
      showAlert("Missing Info", "Please select a doctor.");
      return;
    }
    const doc = state.doctors[Number(apptDoctor.value)];
    const date = apptDate.value || todayIso();
    const time = formatTime12h(apptTime.value);
    const clinic = doc.spec;

    if (isDoctorBusy(doc.name, time)) {
      showAlert(
        "Conflict",
        "This doctor already has an appointment at that time.\nPlease choose a different time."
      );
      return;
    }

    state.appointments.push({
      patientName: patient,
      doctorName: doc.name,
      date,
      time,
      clinicName: clinic,
      status: "Scheduled",
    });
    saveState();

    showAlert(
      "Success",
      `Appointment booked!\n\nPatient: ${patient}\nDoctor: ${doc.name}\nDate: ${date}  Time: ${time}`
    );

    apptPatientName.value = "";
    apptDoctor.value = "";
    apptClinic.value = "";
    availBanner.classList.add("hidden");

    renderAppointments();
    renderDashboard();
  });

  document.getElementById("clearBookingBtn").addEventListener("click", () => {
    apptPatientName.value = "";
    apptDoctor.value = "";
    apptClinic.value = "";
    availBanner.classList.add("hidden");
    renderDoctorAppointments();
  });

  function renderDoctorAppointments() {
    const tbody = document.getElementById("docApptBody");
    if (apptDoctor.value === "") {
      tbody.innerHTML = `<tr><td colspan="4" class="empty-row">Select a doctor to view today's schedule.</td></tr>`;
      return;
    }
    const doc = state.doctors[Number(apptDoctor.value)];
    const today = todayIso();
    const rows = state.appointments.filter(
      (a) => a.doctorName === doc.name && a.date === today
    );
    if (rows.length === 0) {
      tbody.innerHTML = `<tr><td colspan="4" class="empty-row">No appointments today for ${escapeHtml(doc.name)}.</td></tr>`;
      return;
    }
    tbody.innerHTML = rows
      .map(
        (a) => `
      <tr>
        <td>${escapeHtml(a.patientName)}</td>
        <td>${escapeHtml(a.time)}</td>
        <td>${escapeHtml(a.clinicName)}</td>
        <td>${escapeHtml(a.status)}</td>
      </tr>`
      )
      .join("");
  }

  function renderAppointments() {
    populateDoctorSelect();
    renderDoctorAppointments();
    const tbody = document.getElementById("allApptBody");
    if (state.appointments.length === 0) {
      tbody.innerHTML = `<tr><td colspan="6" class="empty-row">No appointments scheduled yet.</td></tr>`;
      return;
    }
    tbody.innerHTML = state.appointments
      .map(
        (a) => `
      <tr>
        <td>${escapeHtml(a.patientName)}</td>
        <td>${escapeHtml(a.doctorName)}</td>
        <td>${escapeHtml(a.clinicName)}</td>
        <td>${escapeHtml(a.date)}</td>
        <td>${escapeHtml(a.time)}</td>
        <td>${statusBadgeHtml(a.status)}</td>
      </tr>`
      )
      .join("");
  }

  // ---------------- Patients ----------------
  const patientSearch = document.getElementById("patientSearch");
  const patientListEl = document.getElementById("patientList");
  const patientDetailEl = document.getElementById("patientDetailPanel");

  patientSearch.addEventListener("input", renderPatientList);

  function renderPatientList() {
    const query = patientSearch.value.trim().toLowerCase();
    patientListEl.innerHTML = "";
    state.patients.forEach((p, idx) => {
      const combined = `${p.name}\n${p.id}`.toLowerCase();
      if (query && !combined.includes(query)) return;
      const item = document.createElement("div");
      item.className = "patient-item" + (idx === selectedPatientIndex ? " selected" : "");
      item.innerHTML = `
        <div class="patient-item-name">${escapeHtml(p.name)}</div>
        <div class="patient-item-id">${escapeHtml(p.id)}</div>
      `;
      item.addEventListener("click", () => {
        selectedPatientIndex = idx;
        renderPatientList();
        renderPatientDetail();
      });
      patientListEl.appendChild(item);
    });
  }

  function renderPatientDetail() {
    if (selectedPatientIndex < 0 || selectedPatientIndex >= state.patients.length) {
      patientDetailEl.innerHTML = `<div class="empty-placeholder">← Select a patient from the list</div>`;
      return;
    }
    const p = state.patients[selectedPatientIndex];

    const recordsHtml =
      !p.records || p.records.length === 0
        ? `<div style="color:#9ca3af;padding:20px;">No medical records yet. Click '+ Add Medical Record' to add one.</div>`
        : p.records
            .map((rec) => {
              const doc = state.doctors.find((d) => d.id === rec.doctorId);
              const docName = doc ? doc.name : "Unknown";
              return `
              <div class="timeline-row">
                <div class="timeline-marker">
                  <span class="timeline-dot">●</span>
                  <div class="timeline-line"></div>
                </div>
                <div class="card timeline-card">
                  <div class="timeline-card-head">
                    <span class="timeline-date">${escapeHtml(rec.date)}</span>
                    ${specBadgeHtml(rec.clinic)}
                  </div>
                  <div class="timeline-doc">Doctor: ${escapeHtml(docName)}</div>
                  <div class="timeline-recid">Record ID: ${escapeHtml(rec.recordId)}</div>
                  <div>${escapeHtml(rec.diagnosis)}</div>
                </div>
              </div>`;
            })
            .join("");

    patientDetailEl.innerHTML = `
      <div class="card patient-info-grid">
        <div>
          <div class="info-label">Patient Name</div>
          <div class="info-value">${escapeHtml(p.name)}</div>
        </div>
        <div>
          <div class="info-label">Patient ID</div>
          <div class="info-value">${escapeHtml(p.id)}</div>
        </div>
        <div>
          <div class="info-label">Age</div>
          <div class="info-value">${escapeHtml(p.age)} years</div>
        </div>
        <div>
          <div class="info-label">Insurance</div>
          <div class="info-value">${escapeHtml(p.insurance || "None")}</div>
        </div>
      </div>

      <div class="card action-bar">
        <button id="addRecordBtn" class="btn primary-btn" type="button">+ Add Medical Record</button>
        <button id="editPatientBtn" class="btn secondary-btn" type="button">✎ Edit Patient Info</button>
      </div>

      <h2 class="section-title">Medical Records Timeline</h2>
      <div class="timeline">${recordsHtml}</div>
    `;

    document.getElementById("addRecordBtn").addEventListener("click", showAddRecordDialog);
    document.getElementById("editPatientBtn").addEventListener("click", showEditPatientDialog);
  }

  document.getElementById("addPatientBtn").addEventListener("click", () => {
    openModal(
      "Add New Patient",
      `
      <div class="field">
        <label>Patient Name *</label>
        <input id="mPatName" type="text" placeholder="Full name" />
      </div>
      <div class="field">
        <label>Patient ID *</label>
        <input id="mPatId" type="text" placeholder="e.g. P-105" />
      </div>
      <div class="field">
        <label>Age</label>
        <input id="mPatAge" type="number" min="0" max="130" value="25" />
      </div>
      <label class="check-label">
        <input id="mPatHasIns" type="checkbox" /> Has Insurance
      </label>
      <div class="field">
        <select id="mPatIns" disabled>
          <option value="AXA">AXA</option>
          <option value="Metlife">Metlife</option>
          <option value="Allianz">Allianz</option>
        </select>
      </div>
      <div class="modal-actions">
        <button id="mPatCancel" class="btn secondary-btn" type="button">Cancel</button>
        <button id="mPatSave" class="btn primary-btn" type="button">Add Patient</button>
      </div>`,
      (close) => {
        const hasIns = document.getElementById("mPatHasIns");
        const insSel = document.getElementById("mPatIns");
        hasIns.addEventListener("change", () => {
          insSel.disabled = !hasIns.checked;
        });
        document.getElementById("mPatCancel").addEventListener("click", close);
        document.getElementById("mPatSave").addEventListener("click", () => {
          const name = document.getElementById("mPatName").value.trim();
          const id = document.getElementById("mPatId").value.trim();
          const age = parseInt(document.getElementById("mPatAge").value, 10) || 0;
          if (!name) {
            showAlert("Missing", "Please enter a patient name.");
            return;
          }
          if (!id) {
            showAlert("Missing", "Please enter a patient ID.");
            return;
          }
          if (state.patients.some((pt) => pt.id === id)) {
            showAlert("Duplicate", "A patient with this ID already exists.");
            return;
          }
          const insurance = hasIns.checked ? insSel.value : "None";
          state.patients.push({ name, id, age, insurance, records: [] });
          selectedPatientIndex = state.patients.length - 1;
          saveState();
          close();
          renderPatients();
          renderDashboard();
          showAlert("Added", `${name} has been added successfully.`);
        });
      }
    );
  });

  function showEditPatientDialog() {
    if (selectedPatientIndex < 0) return;
    const p = state.patients[selectedPatientIndex];
    const hasInsurance = p.insurance && p.insurance !== "None";
    openModal(
      "Edit Patient Information",
      `
      <div class="field">
        <label>Patient Name</label>
        <input id="ePatName" type="text" value="${escapeHtml(p.name)}" />
      </div>
      <div class="field">
        <label>Patient ID (read-only)</label>
        <input type="text" class="readonly-input" value="${escapeHtml(p.id)}" readonly />
      </div>
      <div class="field">
        <label>Age</label>
        <input id="ePatAge" type="number" min="0" max="130" value="${escapeHtml(p.age)}" />
      </div>
      <label class="check-label">
        <input id="ePatHasIns" type="checkbox" ${hasInsurance ? "checked" : ""} /> Has Insurance
      </label>
      <div class="field">
        <select id="ePatIns" ${hasInsurance ? "" : "disabled"}>
          <option value="AXA" ${p.insurance === "AXA" ? "selected" : ""}>AXA</option>
          <option value="Metlife" ${p.insurance === "Metlife" ? "selected" : ""}>Metlife</option>
          <option value="Allianz" ${p.insurance === "Allianz" ? "selected" : ""}>Allianz</option>
        </select>
      </div>
      <div class="modal-actions">
        <button id="ePatCancel" class="btn secondary-btn" type="button">Cancel</button>
        <button id="ePatSave" class="btn primary-btn" type="button">Save Changes</button>
      </div>`,
      (close) => {
        const hasIns = document.getElementById("ePatHasIns");
        const insSel = document.getElementById("ePatIns");
        hasIns.addEventListener("change", () => {
          insSel.disabled = !hasIns.checked;
        });
        document.getElementById("ePatCancel").addEventListener("click", close);
        document.getElementById("ePatSave").addEventListener("click", () => {
          const name = document.getElementById("ePatName").value.trim();
          const age = parseInt(document.getElementById("ePatAge").value, 10) || 0;
          if (!name) {
            showAlert("Missing", "Name cannot be empty.");
            return;
          }
          p.name = name;
          p.age = age;
          p.insurance = hasIns.checked ? insSel.value : "None";
          saveState();
          close();
          renderPatients();
          showAlert("Updated", "Patient information updated successfully.");
        });
      }
    );
  }

  function showAddRecordDialog() {
    if (selectedPatientIndex < 0) return;
    const p = state.patients[selectedPatientIndex];
    const docOptions = state.doctors
      .map((d) => `<option value="${d.id}">[${d.id}] ${escapeHtml(d.name)} — ${escapeHtml(d.spec)}</option>`)
      .join("");

    openModal(
      "Add New Medical Record",
      `
      <div class="field">
        <label>Date</label>
        <input id="rDate" type="date" value="${todayIso()}" />
      </div>
      <div class="field">
        <label>Clinic</label>
        <select id="rClinic">
          <option value="ENT">ENT</option>
          <option value="Dermatology">Dermatology</option>
          <option value="Cardiology">Cardiology</option>
        </select>
      </div>
      <div class="field">
        <label>Doctor</label>
        <select id="rDoctor">${docOptions}</select>
      </div>
      <div class="field">
        <label>Diagnosis / Notes</label>
        <textarea id="rDiag" placeholder="Enter diagnosis and treatment notes..."></textarea>
      </div>
      <div class="modal-actions">
        <button id="rCancel" class="btn secondary-btn" type="button">Cancel</button>
        <button id="rSave" class="btn primary-btn" type="button">Save Record</button>
      </div>`,
      (close) => {
        document.getElementById("rCancel").addEventListener("click", close);
        document.getElementById("rSave").addEventListener("click", () => {
          const diag = document.getElementById("rDiag").value.trim();
          if (!diag) {
            showAlert("Missing", "Please enter a diagnosis.");
            return;
          }
          state.recCounter += 1;
          const record = {
            recordId: `REC-${state.recCounter}`,
            date: document.getElementById("rDate").value || todayIso(),
            clinic: document.getElementById("rClinic").value,
            doctorId: Number(document.getElementById("rDoctor").value),
            diagnosis: diag,
          };
          p.records = p.records || [];
          p.records.push(record);
          saveState();
          close();
          renderPatientDetail();
          showAlert("Saved", "Medical record added successfully.");
        });
      }
    );
  }

  function renderPatients() {
    renderPatientList();
    renderPatientDetail();
  }

  // ---------------- Financial ----------------
  const finPatientId = document.getElementById("finPatientId");
  const finClinic = document.getElementById("finClinic");
  const finInsurance = document.getElementById("finInsurance");
  const finBasePrice = document.getElementById("finBasePrice");
  const finInsuranceCovers = document.getElementById("finInsuranceCovers");
  const finPatientPays = document.getElementById("finPatientPays");
  const finCardHolder = document.getElementById("finCardHolder");
  const finCardNumber = document.getElementById("finCardNumber");
  const finExpiry = document.getElementById("finExpiry");
  const finCvv = document.getElementById("finCvv");

  function updateBillBreakdown() {
    const clinic = finClinic.value;
    if (!clinic || !CLINIC_PRICES[clinic]) {
      finBasePrice.textContent = "—";
      finInsuranceCovers.textContent = "—";
      finPatientPays.textContent = "—";
      return;
    }
    const base = CLINIC_PRICES[clinic];
    const pct = INSURANCE_RATES[finInsurance.value] || 0;
    const covers = base * pct;
    const pay = base - covers;
    finBasePrice.textContent = `${base.toFixed(0)} PKR`;
    finInsuranceCovers.textContent = `-${covers.toFixed(0)} PKR  (${Math.round(pct * 100)}%)`;
    finPatientPays.textContent = `${pay.toFixed(0)} PKR`;
  }

  finClinic.addEventListener("change", updateBillBreakdown);
  finInsurance.addEventListener("change", updateBillBreakdown);

  document.getElementById("processPaymentBtn").addEventListener("click", () => {
    const pidRaw = finPatientId.value.trim();
    const clinic = finClinic.value;
    const holder = finCardHolder.value.trim();
    const cardNum = finCardNumber.value.trim();
    const cvv = finCvv.value.trim();

    if (!pidRaw) {
      showAlert("Missing", "Please enter a Patient ID.");
      return;
    }
    if (!clinic || !CLINIC_PRICES[clinic]) {
      showAlert("Missing", "Please select a clinic.");
      return;
    }
    if (!holder) {
      showAlert("Missing", "Please enter the card holder name.");
      return;
    }
    if (cardNum.length < 8) {
      showAlert("Invalid Card", "Card number must be at least 8 digits.");
      return;
    }
    if (cvv.length < 3) {
      showAlert("Invalid CVV", "CVV must be at least 3 digits.");
      return;
    }

    const base = CLINIC_PRICES[clinic];
    const pct = INSURANCE_RATES[finInsurance.value] || 0;
    const insCovers = base * pct;
    const patientPay = base - insCovers;

    const numericId = parseInt(pidRaw.replace(/[^0-9]/g, ""), 10) || 0;
    state.bills.push({
      billId: state.billCounter++,
      patientId: numericId,
      serviceDetails: `${clinic} Consultation`,
      totalAmount: patientPay,
      insuranceCoverage: insCovers,
      issuedDate: todayIso(),
    });
    saveState();

    showAlert("Success", `Payment of ${patientPay.toFixed(0)} PKR processed successfully!`);

    finPatientId.value = "";
    finCardHolder.value = "";
    finCardNumber.value = "";
    finExpiry.value = "";
    finCvv.value = "";
    finClinic.value = "";
    finInsurance.value = "None";
    updateBillBreakdown();

    renderFinancial();
    renderDashboard();
  });

  function renderFinancial() {
    let totalPatient = 0;
    let totalInsurance = 0;
    const tbody = document.getElementById("billsBody");

    if (state.bills.length === 0) {
      tbody.innerHTML = `<tr><td colspan="5" class="empty-row">No billing records yet.</td></tr>`;
    } else {
      tbody.innerHTML = state.bills
        .map((b) => {
          totalPatient += b.totalAmount;
          totalInsurance += b.insuranceCoverage;
          const billCode = `B${String(b.billId).padStart(3, "0")}`;
          return `
          <tr>
            <td>${escapeHtml(billCode)}</td>
            <td>P${escapeHtml(b.patientId)}</td>
            <td>${escapeHtml(b.serviceDetails)}</td>
            <td>${escapeHtml(b.totalAmount.toFixed(0))}</td>
            <td>${escapeHtml(b.issuedDate)}</td>
          </tr>`;
        })
        .join("");
    }

    document.getElementById("finTotalPatient").textContent = `${totalPatient.toFixed(0)} PKR`;
    document.getElementById("finTotalInsurance").textContent = `${totalInsurance.toFixed(0)} PKR`;
    document.getElementById("finNetRevenue").textContent = `${(totalPatient + totalInsurance).toFixed(0)} PKR`;
  }

  // ---------------- Doctors Schedule ----------------
  function renderSchedule() {
    const grid = document.getElementById("scheduleGrid");
    grid.innerHTML = DAYS.map((day) => {
      const docIds = state.schedule[day] || [];
      const cardsHtml =
        docIds.length === 0
          ? `<div class="no-shifts">No shifts</div>`
          : docIds
              .map((docId) => {
                const doc = state.doctors.find((d) => d.id === docId);
                if (!doc) return "";
                return `
                  <div class="doc-card">
                    <div class="doc-card-name">${escapeHtml(doc.name)}</div>
                    <div class="doc-card-spec">${escapeHtml(doc.spec)}</div>
                    <div>${specBadgeHtml(doc.spec)}</div>
                  </div>`;
              })
              .join("");
      return `
        <div class="day-col">
          <div class="day-header">${day}</div>
          ${cardsHtml}
        </div>`;
    }).join("");

    const availList = document.getElementById("availDoctorsList");
    availList.innerHTML = state.doctors
      .map(
        (d) => `
      <div class="avail-doc-item">
        <div class="avail-doc-name">${escapeHtml(d.name)}</div>
        <div class="avail-doc-spec">${escapeHtml(d.spec)}</div>
      </div>`
      )
      .join("");
  }

  document.getElementById("addDocSchedBtn").addEventListener("click", () => {
    const docOptions = state.doctors
      .map((d, idx) => `<option value="${idx}">[${d.id}] ${escapeHtml(d.name)} — ${escapeHtml(d.spec)}</option>`)
      .join("");
    const dayChecks = DAYS.map(
      (day) => `<label class="check-label"><input type="checkbox" class="sched-day-cb" value="${day}" /> ${day}</label>`
    ).join("");

    openModal(
      "Add Doctor to Schedule",
      `
      <div class="field">
        <label>Doctor</label>
        <select id="sAddDoc">${docOptions}</select>
      </div>
      <div class="field">
        <label>Assign to Days</label>
        <div class="days-check-grid">${dayChecks}</div>
      </div>
      <div class="modal-actions">
        <button id="sAddCancel" class="btn secondary-btn" type="button">Cancel</button>
        <button id="sAddConfirm" class="btn primary-btn" type="button">Add to Schedule</button>
      </div>`,
      (close) => {
        document.getElementById("sAddCancel").addEventListener("click", close);
        document.getElementById("sAddConfirm").addEventListener("click", () => {
          const doc = state.doctors[Number(document.getElementById("sAddDoc").value)];
          const checked = Array.from(document.querySelectorAll(".sched-day-cb:checked")).map(
            (cb) => cb.value
          );
          if (checked.length === 0) {
            showAlert("No Days", "Please select at least one day.");
            return;
          }
          checked.forEach((day) => {
            state.schedule[day] = state.schedule[day] || [];
            if (!state.schedule[day].includes(doc.id)) {
              state.schedule[day].push(doc.id);
            }
          });
          saveState();
          close();
          renderSchedule();
          showAlert("Done", `${doc.name} added to schedule.`);
        });
      }
    );
  });

  document.getElementById("removeDocSchedBtn").addEventListener("click", () => {
    const docOptions =
      `<option value="">Select doctor</option>` +
      state.doctors.map((d, idx) => `<option value="${idx}">${escapeHtml(d.name)}</option>`).join("");
    const dayOptions =
      `<option value="">Select day</option>` +
      DAYS.map((day) => `<option value="${day}">${day}</option>`).join("");

    openModal(
      "Remove Doctor from Schedule",
      `
      <div style="color:#6b7280;">Select a doctor and day to remove from the schedule:</div>
      <div class="field">
        <label>Doctor</label>
        <select id="sRemDoc">${docOptions}</select>
      </div>
      <div class="field">
        <label>Day</label>
        <select id="sRemDay">${dayOptions}</select>
      </div>
      <div class="warn-box">⚠ This will remove the doctor from the selected day's schedule.</div>
      <div class="modal-actions">
        <button id="sRemCancel" class="btn secondary-btn" type="button">Cancel</button>
        <button id="sRemConfirm" class="btn danger-btn" type="button">Remove from Schedule</button>
      </div>`,
      (close) => {
        document.getElementById("sRemCancel").addEventListener("click", close);
        document.getElementById("sRemConfirm").addEventListener("click", () => {
          const docIdx = document.getElementById("sRemDoc").value;
          const day = document.getElementById("sRemDay").value;
          if (docIdx === "" || !day) {
            showAlert("Select", "Please select a doctor and a day.");
            return;
          }
          const doc = state.doctors[Number(docIdx)];
          const list = state.schedule[day] || [];
          const pos = list.indexOf(doc.id);
          if (pos === -1) {
            showAlert("Not Found", `${doc.name} is not scheduled on ${day}.`);
            return;
          }
          list.splice(pos, 1);
          saveState();
          close();
          renderSchedule();
          showAlert("Done", `${doc.name} removed from ${day}.`);
        });
      }
    );
  });

  function renderAll() {
    renderDashboard();
    renderAppointments();
    renderPatients();
    renderFinancial();
    renderSchedule();
  }

  renderAll();
})();
