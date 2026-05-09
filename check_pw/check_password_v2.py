import string
from itertools import pairwise

def check_password_v2(mypassword: str) -> bool:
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
    
    def _has_repeading(pw: str, max_count: int = 3) -> bool:
        consec_counter = rep_counter = 1
        for a,b in pairwise(pw):
            diff = abs(ord(b) - ord(a))

            consec_counter = consec_counter + 1 if diff == 0 else 1
            rep_counter = rep_counter + 1 if diff == 1 else 1

            if rep_counter > max_count or consec_counter > max_count:
                return True
        return False

    if len(mypassword) < 9:
        print("Password too short!")
        return False
    
    if not any(c in string.digits for c in mypassword):
        print("Password contains no number!")
        return False

    if not any(c in string.punctuation for c in mypassword):
        print("Password contains no special character!")
        return False
 
    if not any(c in string.ascii_uppercase for c in mypassword):
        print("Password contains no uppercase letter!")
        return False
    
    if _has_repeading(mypassword):
        print("Password contains more than 3 consecutive or repeated characters!")
        return False
 
    print("Strong password")
    return True


