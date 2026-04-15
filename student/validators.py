# Custom Exception for Week 11
class GrievanceValidationError(Exception):
    """Custom exception for student grievance validation errors."""
    pass

def validate_roll_id(roll_id):
    # Week 11: Raising exceptions instead of just printing
    if not roll_id.isdigit():
        raise GrievanceValidationError("Roll ID must contain only numbers.")
    if len(roll_id) != 10:
        raise GrievanceValidationError("Roll ID must be exactly 10 digits.")
    return True

def validate_name(name):
    if len(name.strip()) < 3:
        raise GrievanceValidationError("Student name is too short (min 3 chars).")
    return True