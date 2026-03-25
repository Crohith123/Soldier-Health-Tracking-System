bool getResponse(String cmd, String response, int timeout)
{
    Serial.println(cmd);
    current_time = millis();
    gsm_response = "";
    int index = -1;
    int network_status = 0;

    gsm.println(cmd);
    while (true)
    {
        if (gsm.available())
        {
            gsm_response = gsm.readString();
            gsm_response.trim();
            Serial.println(gsm_response);
            index = gsm_response.indexOf(response);
            if (cmd == "AT+CREG?")
            {
                network_status = gsm_response.substring(gsm_response.indexOf(',') + 1, gsm_response.indexOf(',') + 2).toInt();
                if (network_status == 1 || network_status == 5|| network_status == 6)
                {
                    Serial.println(F("GSM Network registered!"));
                    return true;
                }
                else
                {
                    Serial.println(F("ERROR: Failed to register network."));
                    Serial.println(F("       Press RESET."));
                    return false;
                }
            }
            else
            {
                if (index >= 0)
                {
                    return true;
                }
            }
        }
        if (millis() - current_time >= timeout)
        {
            Serial.println(F("ERROR: GSM response timeout."));
            Serial.println(F("       Press RESET."));
            return false;
        }
    }
}

bool registerNumber(void)
{
    while (!getResponse(F("AT+CNMI=1,2,0,0,0"), OK, 1000))
        ;

    gsm_response = "";
    int start_index = -1;
    int stop_index = -1;
    while (true)
    {
        if (gsm.available())
        {
            gsm_response = gsm.readString();
            gsm_response.trim();
            Serial.println(gsm_response);
            start_index = gsm_response.indexOf('*');
            stop_index = gsm_response.indexOf('#');
            if (start_index >= 0)
            {
                phone_number = gsm_response.substring(start_index + 1, stop_index);
                return true;
            }
        }
    }
}

void initializeGSM(void)
{
    gsm.begin(115200);
    delay(10000);
    gsm.println(F("AT+IPR=9600"));
    delay(10000);
    gsm.end();
    gsm.begin(9600);
}

bool connectGSM(void)
{
    while (!getResponse(F("ATE0"), OK, 1000))
        ;
    while (!getResponse(F("AT+CLIP=1"), OK, 1000))
        ;
    while (!getResponse(F("AT+CVHU=0"), OK, 1000))
        ;
    while (!getResponse(F("AT+CTZU=1"), OK, 1000))
        ;
    while (!getResponse(F("AT+CMGF=1"), OK, 1000))
        ;
    while (!getResponse(F("AT+CNMI=0,0,0,0"), OK, 1000))
        ;
    while (!getResponse(F("AT+CSQ"), OK, 1000))
        ;
    while (!getResponse(F("AT+CREG?"), OK, 1000))
        ;
    while (!getResponse(F("AT+CGREG?"), OK, 1000))
        ;
    while (!getResponse(F("AT+CMGD=1,4"), OK, 1000))
        ;
    return true;
}

void sendSMS(String number, String sms)
{
    while (!getResponse(F("AT+CMGF=1"), OK, 1000))
        ;
    while (!getResponse("AT+CMGS=\"" + number + "\"\r", ">", 1000))
        ;
    gsm.print(sms);
    delay(1000);
    gsm.println((char)26);
}
