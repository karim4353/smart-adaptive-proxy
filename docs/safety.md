# Safety & Regulatory

AVERTISSEMENT : Ce dépôt contient un prototype destiné aux tests en laboratoire avec données simulées. Ne pas utiliser pour émettre des signaux RF en extérieur sans autorisations réglementaires et contrôles de sécurité. Les clés et certificats doivent être des placeholders et ne jamais être commités.

## Recommendations
- Use a shielded RF test bench for any live RF emissions.
- Obtain regulatory authorizations before outdoor tests.
- Use KMS/HSM for production key management (TODO).
- Never embed production keys in the repository. Use $[PLACEHOLDER] in examples.

## TODO (security/hardening)
- Integrate hardware HSM or KMS for private keys.
- Use mTLS with certificate rotation and revocation checks.
- Add RBAC and authenticated access to /metrics and control endpoints.
- Audit cryptographic code and conduct fuzzing and penetration testing.
