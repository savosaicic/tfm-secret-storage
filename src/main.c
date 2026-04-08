#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <psa/protected_storage.h>
#include <string.h>

LOG_MODULE_REGISTER(tfm_secret_storage);

#define SECRET_UID ((psa_storage_uid_t)0x53454352)
#define SECRET_VAL "hello"
#define SECRET_MAX 32

int main(void)
{
  psa_status_t status;
  uint8_t buf[SECRET_MAX] = {0};
  size_t len = 0;

  status = psa_ps_get(SECRET_UID, 0, sizeof(buf) - 1, buf, &len);
  if (status == PSA_ERROR_DOES_NOT_EXIST) {
    LOG_INF("secret not found, writing \"%s\"", SECRET_VAL);
    status = psa_ps_set(SECRET_UID, strlen(SECRET_VAL), SECRET_VAL,
                        PSA_STORAGE_FLAG_NONE);
    if (status != PSA_SUCCESS) {
      LOG_ERR("psa_ps_set failed: %d", status);
      return 0;
    }
    status = psa_ps_get(SECRET_UID, 0, sizeof(buf) - 1, buf, &len);
  }

  if (status != PSA_SUCCESS) {
    LOG_ERR("psa_ps_get failed: %d", status);
    return 0;
  }

  buf[len] = '\0';
  LOG_INF("secret = \"%s\" (%u bytes)", buf, len);

  while (1) {
    k_sleep(K_FOREVER);
  }
  return 0;
}
