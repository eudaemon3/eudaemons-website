import string

def check_password_v1(mypassword: str) -> bool:
    """
    Function to ckeck if a given string is a valid password.

    Parameters
    ----------
    mypassword : str
        Password string which should be validated

    Returns
    -------
    bool : Bolean value if password is valid or invalid
    """
    
    len_pw = len(mypassword)
    if len_pw < 9:
        print('Passwort too short!')
        return False

    cont_num = False
    cont_special = False
    cont_upper = False

    consec_counter = 1
    rep_counter = 1

    for i in range(len_pw):
        num = ord(mypassword[i])  
        
        if ord('0') <= num <= ord('9'):
            cont_num = True
        if ord('A') <= num <= ord('Z'):
            cont_upper = True
        if mypassword[i] in string.punctuation:
            cont_special = True

        if (i > 0):
            diff = abs(ord(mypassword[i]) - ord(mypassword[i-1]))

            consec_counter = consec_counter + 1 if diff == 0 else 1
            rep_counter = rep_counter + 1 if diff == 1 else 1

            if consec_counter > 3 or rep_counter > 3:
                print("Password contains more than 3 consecutive or repeated characters!")
                return False

    if not cont_num:
        print("Password contains no number!")
        return False
    if not cont_special:
        print("Password contains no spcial character!")
        return False
    if not cont_upper:
        print("Password contains no uppercase letter!")
        return False
    
    print("Strong Password!")
    return True

