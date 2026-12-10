FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    qt6-base-dev \
    qmake6 \
    g++ \
    make \
    libxcb-cursor0 \
    libxcb-icccm4 \
    libxcb-image0 \
    libxcb-keysyms1 \
    libxcb-randr0 \
    libxcb-render-util0 \
    libxcb-shape0 \
    libxcb-xfixes0 \
    libxkbcommon-x11-0 \
    libgl1 \
    libegl1 \
    xvfb \
    openbox \
    x11vnc \
    novnc \
    websockify \
    fonts-dejavu-core \
    fonts-noto-color-emoji \
    && rm -rf /var/lib/apt/lists/* \
    && printf '<!DOCTYPE html><html><head><meta http-equiv="refresh" content="0; url=vnc.html?autoconnect=true&resize=scale"></head><body>Loading IST Hospital System...</body></html>\n' > /usr/share/novnc/index.html

RUN if id -u 1000 >/dev/null 2>&1; then \
        EXISTING_USER="$(id -nu 1000)"; \
        if [ "$EXISTING_USER" != "user" ]; then \
            usermod -l user -d /home/user -m "$EXISTING_USER"; \
            groupmod -n user "$EXISTING_USER" || true; \
        fi; \
    else \
        useradd -m -u 1000 user; \
    fi

WORKDIR /home/user/app

COPY HospitalSystem/ /tmp/build/
COPY PatientRecords/dashboardpage.* PatientRecords/patientspage.* /tmp/build/
COPY AppointmentSystem/appointmentspage.* /tmp/build/
COPY FinancialSystem/financialpage.* /tmp/build/
COPY ClinicsAndDoctors/schedulepage.* /tmp/build/

RUN cd /tmp/build \
    && qmake6 AlNoorHospital.pro \
    && make -j"$(nproc)" \
    && cp AlNoorHospital /home/user/app/AlNoorHospital \
    && rm -rf /tmp/build

COPY doctors.txt patient.txt mr.txt start.sh ./

RUN chmod +x /home/user/app/AlNoorHospital /home/user/app/start.sh \
    && chown -R user:user /home/user/app

USER user

ENV HOME=/home/user \
    DISPLAY=:0 \
    QT_QPA_PLATFORM=xcb \
    QT_X11_NO_MITSHM=1 \
    PORT=7860

EXPOSE 7860

CMD ["./start.sh"]
