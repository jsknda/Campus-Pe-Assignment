import re
 
def check_password(password):
    score = 0
    recommendations = []
 
    # Check 1: Length (minimum 8 characters)
    if len(password) >= 8:
        score += 1
    else:
        recommendations.append("Make your password at least 8 characters long.")
 
    # Check 2: Uppercase letters
    if re.search(r'[A-Z]', password):
        score += 1
    else:
        recommendations.append("Add at least one uppercase letter (A-Z).")
 
    # Check 3: Lowercase letters
    if re.search(r'[a-z]', password):
        score += 1
    else:
        recommendations.append("Add at least one lowercase letter (a-z).")
 
    # Check 4: Numbers
    if re.search(r'[0-9]', password):
        score += 1
    else:
        recommendations.append("Add at least one number (0-9).")
 
    # Check 5: Special characters
    if re.search(r'[!@#$%^&*(),.?":{}|<>_\-]', password):
        score += 1
    else:
        recommendations.append("Add at least one special character (e.g. !, @, #, $).")
 
    # Determine strength label
    if score <= 2:
        strength = "Weak"
    elif score <= 4:
        strength = "Medium"
    else:
        strength = "Strong"
 
    return score, strength, recommendations
 
 
def main():
    print("==============================")
    print("   Password Strength Checker  ")
    print("==============================")
 
    password = input("Enter your password: ")
 
    score, strength, recommendations = check_password(password)
 
    print(f"\nPassword : {'*' * len(password)}")
    print(f"Score    : {score}/5")
    print(f"Strength : {strength}")
 
    if recommendations:
        print("\nRecommendations to improve your password:")
        for i, tip in enumerate(recommendations, 1):
            print(f"  {i}. {tip}")
    else:
        print("\nGreat job! Your password meets all the criteria.")
 
 
if __name__ == "__main__":
    main()
